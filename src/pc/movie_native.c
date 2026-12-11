// Native movies: the parts of the Psy-Q libraries that src/main/34F3C.c uses
// and PSY-Z lacks or leaves unimplemented.
//
// - libcd streaming (St*, CdRead2). On the PS1 the CD drive raises an
//   interrupt for each data sector, and StCdInterrupt puts the sector in the
//   ring buffer that StSetRing names. Here a simulated drive head passes the
//   sectors at the drive's rate (150 a second in double speed) and reads them
//   from the disc image; each sector the head has passed goes through
//   StCdSector, a port of StCdInterrupt (asm/us/main/psxsdk/libcd/c_011.s).
//   The ring layout, the frame states and the functions that read the ring
//   follow the library (PSY-Z's decomp of c_002 to c_010). The head runs only
//   when the game calls the stream library, so StGetNext, StRingStatus and
//   StFreeRing first move it to the present. As on the PS1, a sector that
//   finds the ring full is lost. The PS1 drive and game run in step; here
//   the host can stop the game thread for a while (other load, a slow read
//   of the disc image over NFS), and the head would then fill the 36-sector
//   ring, 240 ms of reading, before the game runs again. Two rules keep the
//   PS1 timing: a gap of more than HEAD_STALL_NS between two calls pauses the
//   head for the excess, and after a gap of more than HEAD_GAP_NS a sector
//   that finds the ring full waits for the game instead of being lost.
//   FF7_MOVIE_REALTIME=1 turns both off.
// - libpress (DecDCT*), on PSY-Z's MDEC core (tools/psyz/psyz/src/psyz/mdec.c).
//   DecDCTout decodes at once and runs the DecDCToutCallback callback, which
//   on the PS1 runs at the end of the MDEC output DMA. The movie callback asks
//   for the next strip from inside it; that strip is decoded after the
//   callback returns, so the callbacks do not nest.
// - DecDCTvlc, written from the MPEG-1 table of DCT coefficients (ISO 11172-2
//   table B.14) with the STR escape (6-bit run, 10-bit level). Its output was
//   compared word for word with a port of the library's own decoder
//   (asm/us/main/psxsdk/libpress/vlc.s) and its tables from SCUS_941.63, on
//   frames of five movies (2026-10-28).
//
// XA audio: CdRead2 sends CdlReadS with CdlModeRT as the library does, and
// PSY-Z then plays the movie's audio sectors (psyz_xa_read in libcd.c) from
// its own file handle; the head here reads the disc image through another.
//
// FF7_MOVIE_SKIP=1 keeps the old path: the field script's movie lock (opcode
// MVLCK) is held from the start, so PMVIE and MOVIE finish at once and MVIEF
// counts up. It is a drive aid for checks that must reach the field after
// the opening movie quickly. The lock is also held when the disc image cannot
// be opened, since no movie could start then.
#include <game.h>
#include <libcd.h>
#include <libetc.h>
#include <libpress.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// PSY-Z's MDEC core (tools/psyz/psyz/src/psyz/mdec.h, not an installed header)
void Psyz_MdecReset(void);
int Psyz_MdecCommand(uint32_t command, const void* data, size_t words);
int Psyz_MdecRead(void* data, size_t words);

#define SECTOR_RAW 2352
// The game's movie loops call the stream library at least once a frame. The
// longest gap between two calls in an opening run on a quiet host was 107 ms
// (2026-10-29), so a gap above HEAD_STALL_NS is the host's, and one above
// HEAD_GAP_NS is long enough to be.
#define HEAD_STALL_NS 150000000
#define HEAD_GAP_NS 100000000
#define ST_SECTOR_DATA 2016 // payload of one stream sector after its 32-byte header

// The movie data of src/main/34F3C.c and src/main/cd.c. Their types are local
// to 34F3C.c, so these are sized blobs; each is larger than its native type.
// MOVIE_ID.BIN: 54 entries of 0x14 bytes, read with CdRead(1, ...), which
// writes a whole sector.
u32 D_8009A1F4[0x800 / 4];
void* D_8006E0FC;
s32 D_8006E100;
s32 D_8006E104;
s32 D_8006E108;
s32 D_8006E10C;
u32 D_8006E110;
u32 D_8006E114;
s32 D_8006E118;
u32 D_80077F3C[0x28 / 4];       // MovieFrameHead, read by the field as a FieldCamera
uint64_t D_80095D88[0x100 / 8]; // MovieDecEnv: 0x3E bytes on the PS1, 0x50 in the 64-bit build
StHEADER D_80075DF0;

// --- libcd streaming ---

// Set on the PS1 when a sector waits for the MDEC output DMA; never here. A
// tentative definition is a common symbol (-fcommon), and the linker then
// takes PSY-Z's cdrom.c, which defines it too, with its own StSetRing.
s32 StCdIntrFlag = 0;
static StHEADER* StRingAddr;
static s32 StRingSize;
static s32 StRingIdx1; // next slot the drive writes
static s32 StRingIdx2; // first slot of the frame being written
static s32 StRingIdx3; // next slot the game reads
static s32 StFinalSector;
static s32 Stframe_no;
static s32 StStartFrame;
static s32 StEndFrame;
static s32 StSTART_FLAG;
static s32 StRgb24;
static s32 StMode;
static s32 StCHANNEL;
static s32 CChannel;
static s16 Stsector_offset;
static void (*StFunc1)(void);
static void (*StFunc2)(void);
static CdlLOC previous_frame_location;
static s32 next_frameid;

static struct {
    FILE* bin;          // the disc image, track 1 (MODE2/2352) at offset 0
    s32 skip;           // FF7_MOVIE_SKIP, or no disc image
    s32 active;         // CdRead2 started a stream and nothing stopped it
    s32 lba;            // next sector under the head
    s32 startLba;       // sector the stream started at
    int64_t startNs;    // when it started
    s32 rate;           // sectors a second
    s32 frames;         // frames completed in the ring
    s32 lostSectors;    // sectors that found the ring full
    int64_t lastPumpNs; // the last call that moved the head
    s32 stalls;         // pauses for a host stall
    int64_t pausedNs;   // time the head paused for them
    int64_t longestNs;  // the longest gap
    s32 realTime;       // FF7_MOVIE_REALTIME: no pause
    u8 raw[SECTOR_RAW]; // the last sector read
} s_Head;

static int64_t NowNs(void) {
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

static void init_ring_status(s32 start, u32 count) {
    u32 i;

    for (i = 0; i < count; i++) {
        *(u32*)&StRingAddr[start + i] = 0;
    }
}

static void data_ready_callback(void) {
    StHEADER* ptr = &StRingAddr[StRingIdx2];

    ptr->id = 2;
    previous_frame_location = ptr->loc;
    next_frameid = ptr->frameCount;
    StRingIdx2 = StRingIdx1;
    if (StFunc1) {
        StFunc1();
    }
    StFinalSector = 0;
    s_Head.frames++;
}

// StCdInterrupt for one data sector, raw as read from the disc (2352 bytes).
// The PS1 reads the sector in CdlModeSize1: the 4-byte header first (its MSF
// becomes the loc of the slot), then the 32-byte stream header, then the
// 2016-byte payload.
static void StCdSector(const u8* raw) {
    const u8* user = raw + 24;
    StHEADER* hdr;
    s32 final = 0;

    if (StFinalSector == 1) {
        return;
    }
    hdr = &StRingAddr[StRingIdx1];
    if (hdr->id != 0) {
        s_Head.lostSectors++;
        return; // the ring is full at the write slot: the sector is lost
    }
    memcpy(hdr, user, sizeof(StHEADER));
    memcpy(&hdr->loc, raw + 12, sizeof(CdlLOC));
    if (StSTART_FLAG == 1 && StStartFrame != 0) {
        if (StStartFrame != (u16)hdr->frameCount) {
            hdr->id = 0;
            return; // before the frame StSetMask starts at
        }
        StSTART_FLAG = 0;
    }
    if (hdr->id != 0x160 || ((hdr->type >> 10) & 0x1F) != CChannel) {
        hdr->id = 0;
        return; // not a stream sector of this channel
    }
    if (Stsector_offset != hdr->secCount || (Stframe_no != 0 && Stframe_no != (u16)hdr->frameCount)) {
        // a sector of the frame was lost: drop what the ring holds of it
        Stframe_no = 0;
        Stsector_offset = 0;
        init_ring_status(StRingIdx2, StRingIdx1 - StRingIdx2);
        StRingIdx1 = StRingIdx2;
        hdr->id = 0;
        return;
    }
    if (hdr->secCount == 0) {
        Stsector_offset = 0;
        Stframe_no = (u16)hdr->frameCount;
        if (StEndFrame != 0 && (u32)Stframe_no >= (u32)StEndFrame) {
            Stframe_no = 0;
            Stsector_offset = 0;
            init_ring_status(StRingIdx2, StRingIdx1 - StRingIdx2);
            StRingIdx1 = StRingIdx2;
            hdr->id = 0;
            StSTART_FLAG = 1;
            if (StFunc2) {
                StFunc2();
            }
            return; // past the frame StSetMask ends at
        }
        if ((u32)(StRingSize - StRingIdx1 - 1) < hdr->nSectors) {
            // the frame does not fit before the end of the ring
            if (StEndFrame == 0) {
                hdr->id = 1;
                StSTART_FLAG = 1;
                if (StFunc2) {
                    StFunc2();
                }
                return;
            }
            if (StRingAddr[0].id != 0) {
                hdr->id = 0;
                s_Head.lostSectors++;
                return;
            }
            hdr->id = 1; // StGetNext goes back to slot 0 here
            StRingIdx1 = 0;
            memcpy(&StRingAddr[0], hdr, sizeof(StHEADER));
            hdr = &StRingAddr[0];
        }
        StRingIdx2 = StRingIdx1;
    }
    Stsector_offset++;
    memcpy((u8*)&StRingAddr[StRingSize] + StRingIdx1 * ST_SECTOR_DATA, user + sizeof(StHEADER), ST_SECTOR_DATA);
    if (hdr->nSectors - 1 == hdr->secCount) {
        StFinalSector = 1;
        Stsector_offset = 0;
        Stframe_no = 0;
        CChannel = StCHANNEL;
        final = 1;
    }
    hdr->id = 3;
    StRingIdx1++;
    if (final) {
        data_ready_callback(); // the end of the sector's DMA on the PS1
    }
}

static void StStopHead(const char* why) {
    if (s_Head.active) {
        INFOF("movie stream stops at sector %d (%s): %d frames, %d sectors lost; %d host stalls, %d ms paused, "
              "longest gap %d ms",
              s_Head.lba, why, s_Head.frames, s_Head.lostSectors, s_Head.stalls, (s32)(s_Head.pausedNs / 1000000),
              (s32)(s_Head.longestNs / 1000000));
    }
    s_Head.active = 0;
}

// The head stays at its sector until the game calls again: due is where it
// would be now.
static void StPauseHead(s32 due) {
    int64_t ns = (int64_t)(due - s_Head.lba) * 1000000000 / s_Head.rate;

    s_Head.startNs += ns;
    s_Head.pausedNs += ns;
    s_Head.stalls++;
}

// Moves the head to the present: every sector it has passed since the last
// call goes to StCdSector, in order. XA audio sectors are not data sectors in
// CdlModeRT (the drive plays them), so they are left out.
static void StPumpHead(void) {
    int64_t now;
    int64_t gap;
    s32 due;

    if (!s_Head.active || !StRingAddr) {
        return;
    }
    now = NowNs();
    gap = now - s_Head.lastPumpNs;
    if (gap > s_Head.longestNs) {
        s_Head.longestNs = gap;
    }
    if (gap > HEAD_STALL_NS && !s_Head.realTime) {
        s_Head.startNs += gap - HEAD_STALL_NS;
        s_Head.pausedNs += gap - HEAD_STALL_NS;
        s_Head.stalls++;
    }
    s_Head.lastPumpNs = now;
    due = s_Head.startLba + (s32)((now - s_Head.startNs) * s_Head.rate / 1000000000);
    while (s_Head.lba < due) {
        s32 lost;

        if (StRingAddr[StRingIdx1].id != 0) {
            if (gap > HEAD_GAP_NS && !s_Head.realTime) {
                StPauseHead(due);
                break;
            }
            // full at the write slot: every sector until the game frees a
            // frame is lost, and none of them changes the stream state
            s_Head.lostSectors += due - s_Head.lba;
            s_Head.lba = due;
            break;
        }
        if (fseek(s_Head.bin, (long)s_Head.lba * SECTOR_RAW, SEEK_SET) != 0 ||
            fread(s_Head.raw, 1, SECTOR_RAW, s_Head.bin) != SECTOR_RAW) {
            StStopHead("end of the disc image");
            return;
        }
        s_Head.lba++;
        if ((s_Head.raw[18] & 0x04) && (CdMode() & CdlModeRT)) {
            continue; // an XA audio sector
        }
        lost = s_Head.lostSectors;
        StCdSector(s_Head.raw);
        if (s_Head.lostSectors != lost && gap > HEAD_GAP_NS && !s_Head.realTime) {
            // a lost sector leaves the stream state as it was: read it again
            s_Head.lostSectors = lost;
            s_Head.lba--;
            StPauseHead(due);
            break;
        }
    }
}

void StClearRing(void) {
    StRingIdx3 = 0;
    StRingIdx2 = 0;
    StRingIdx1 = 0;
    StFinalSector = 0;
    init_ring_status(0, StRingSize);
    StCdIntrFlag = 0;
    Stsector_offset = 0;
    Stframe_no = 0;
}

// The parameter names are those of include/psxsdk/libcd.h.
// NOLINTNEXTLINE(readability-identifier-naming)
void StSetRing(u_long* ring_addr, u_long ring_size1) {
    StRingAddr = (StHEADER*)ring_addr;
    StRingSize = ring_size1;
    StClearRing();
}

void StUnSetRing(void) { StStopHead("StUnSetRing"); }

void StSetMask(u_long mask, u_long start, u_long end) {
    StSTART_FLAG = mask;
    StStartFrame = start;
    StEndFrame = end;
}

// NOLINTNEXTLINE(readability-identifier-naming)
void StSetStream(u_long mode, u_long start_frame, u_long end_frame, void (*func1)(), void (*func2)()) {
    StSetMask(1, start_frame, end_frame);
    StFunc1 = func1;
    StRgb24 = mode & 1;
    CChannel = 0;
    StCHANNEL = 0;
    Stsector_offset = 0;
    Stframe_no = 0;
    StFunc2 = func2;
}

// Sleeps until the head reaches the next sector, so a game loop that waits
// for a frame does not spin at full speed. A stopped head never sleeps.
static void StWaitHead(void) {
    int64_t next;
    int64_t now;
    struct timespec ts;

    if (!s_Head.active) {
        return;
    }
    next = s_Head.startNs + (int64_t)(s_Head.lba + 1 - s_Head.startLba) * 1000000000 / s_Head.rate;
    now = NowNs();
    if (next > now) {
        ts.tv_sec = 0;
        ts.tv_nsec = next - now < 2000000 ? next - now : 2000000;
        nanosleep(&ts, NULL);
    }
}

u_long StGetNext(u_long** addr, u_long** header) {
    StHEADER* ptr;

    StPumpHead();
    if (!StRingAddr) {
        return 1;
    }
    ptr = &StRingAddr[StRingIdx3];
    if (ptr->id == 1) {
        StRingIdx3 = 0;
        if (StEndFrame != 0) {
            ptr->id = 0;
        }
        ptr = &StRingAddr[StRingIdx3];
    }
    if (ptr->id == 2) {
        ptr->id = 4;
        *addr = (u_long*)((u8*)&StRingAddr[StRingSize] + StRingIdx3 * ST_SECTOR_DATA);
        *header = (u_long*)ptr;
        return 0;
    }
    StWaitHead();
    return 1;
}

u_long StFreeRing(u_long* base) {
    s32 idx;
    s32 i;
    s16 nSectors;

    StPumpHead();
    idx = ((u8*)base - (u8*)&StRingAddr[StRingSize]) / ST_SECTOR_DATA;
    nSectors = StRingAddr[idx].nSectors;
    if ((s16)StRingAddr[idx].id != 4) {
        return 1;
    }
    for (i = 0; i < nSectors; i++) {
        StRingAddr[idx + i].id = 0;
    }
    StRingIdx3 = i + idx;
    return 0;
}

// free: free slots; over: slots from the read slot to the write slot
// (asm/us/main/psxsdk/libcd/c_015.s)
void StRingStatus(short* free, short* over) {
    s32 i = StRingSize;

    StPumpHead();
    *free = 0;
    *over = StRingIdx1 - StRingIdx3;
    if (*over < 0) {
        for (i = StRingSize - 1; i >= 0; i--) {
            if (StRingAddr[i].id == 1) {
                break;
            }
        }
        i++;
        *over += i;
    }
    for (i--; i >= 0; i--) {
        if (StRingAddr[i].id == 0) {
            (*free)++;
        }
    }
}

int StGetBackloc(CdlLOC* loc) {
    if (StMode) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&previous_frame_location) + 1, loc);
    return next_frameid;
}

int CdRead2(long mode) {
    u_char param = mode;
    s32 i;

    CdControl(CdlSetmode, &param, NULL);
    if ((mode & CdlModeStream) && s_Head.bin) {
        StMode = (mode & CdlModeSize1) ? 0 : 1;
        s_Head.startLba = s_Head.lba = CdPosToInt(CdLastPos());
        s_Head.startNs = NowNs();
        s_Head.rate = (mode & CdlModeSpeed) ? 150 : 75;
        s_Head.frames = 0;
        s_Head.lostSectors = 0;
        s_Head.lastPumpNs = s_Head.startNs;
        s_Head.stalls = 0;
        s_Head.pausedNs = 0;
        s_Head.longestNs = 0;
        s_Head.realTime = getenv("FF7_MOVIE_REALTIME") && atoi(getenv("FF7_MOVIE_REALTIME"));
        s_Head.active = 1;
        for (i = 0; i < 0x800 / 0x14; i++) {
            if (D_8009A1F4[i * 5] == (u32)s_Head.startLba) {
                break;
            }
        }
        INFOF("movie stream starts at sector %d (movie %d)", s_Head.startLba, i < 0x800 / 0x14 ? i : -1);
    }
    return CdControl(CdlReadS, NULL, NULL);
}

// --- libpress ---

// The library's default tables (PSY-Z's decomp of libpress.c): the luminance
// and chrominance quantization tables, then the IDCT matrix, each after the
// MDEC command that loads it.
static const u32 s_MdecIq[] = {
    0x40000001, 0x13101002, 0x16161310, 0x16161616, 0x1B1A181A, 0x1A1A1B1B, 0x1B1B1A1A, 0x1D1D1D1B, 0x1D222222,
    0x1B1B1D1D, 0x20201D1D, 0x26252222, 0x22232325, 0x28262623, 0x30302828, 0x38382E2E, 0x5345453A, 0x13101002,
    0x16161310, 0x16161616, 0x1B1A181A, 0x1A1A1B1B, 0x1B1B1A1A, 0x1D1D1D1B, 0x1D222222, 0x1B1B1D1D, 0x20201D1D,
    0x26252222, 0x22232325, 0x28262623, 0x30302828, 0x38382E2E, 0x5345453A};
static const u32 s_MdecCoef[] = {
    0x60000000, 0x5A825A82, 0x5A825A82, 0x5A825A82, 0x5A825A82, 0x6A6D7D8A, 0x18F8471C, 0xB8E3E707, 0x82759592,
    0x30FB7641, 0x89BECF04, 0xCF0489BE, 0x764130FB, 0xE7076A6D, 0xB8E38275, 0x7D8A471C, 0x959218F8, 0xA57D5A82,
    0x5A82A57D, 0xA57D5A82, 0x5A82A57D, 0x8275471C, 0x6A6D18F8, 0xE7079592, 0xB8E37D8A, 0x89BE30FB, 0xCF047641,
    0x7641CF04, 0x30FB89BE, 0xB8E318F8, 0x82756A6D, 0x95927D8A, 0xE707471C};

static DecDCCb s_DctOutCb;
static u_long* s_DctOutBuf;
static s32 s_DctOutWords;
static s32 s_DctOutPending;
static s32 s_DctOutBusy;

// Mode 0 resets everything and loads the default tables; mode 1 stops the
// current decode only (MDEC_reset in asm/us/main/psxsdk/libpress/libpress.s).
void DecDCTReset(int mode) {
    if (mode == 0) {
        ResetCallback();
        s_DctOutCb = NULL;
    }
    Psyz_MdecReset();
    s_DctOutPending = 0;
    if (mode == 0) {
        Psyz_MdecCommand(s_MdecIq[0], &s_MdecIq[1], 32);
        Psyz_MdecCommand(s_MdecCoef[0], &s_MdecCoef[1], 32);
    }
}

// The first word of the run-level data is the MDEC command; its low half is
// the number of words that follow. mode bit 0: 24-bit output, bit 1: the STP
// bit of 16-bit output.
void DecDCTin(u_long* runlevel, int mode) {
    u32* buf = (u32*)runlevel;
    if (mode & 1) {
        buf[0] &= ~0x08000000;
    } else {
        buf[0] |= 0x08000000;
    }
    if (mode & 2) {
        buf[0] |= 0x02000000;
    } else {
        buf[0] &= ~0x02000000;
    }
    Psyz_MdecCommand(buf[0], &buf[1], buf[0] & 0xFFFF);
}

void DecDCTout(u_long* cell, int size) {
    s_DctOutBuf = cell;
    s_DctOutWords = size >> 5 << 5; // the DMA moves blocks of 32 words
    s_DctOutPending = 1;
    if (s_DctOutBusy) {
        return; // asked for by the callback: the loop below decodes it
    }
    s_DctOutBusy = 1;
    while (s_DctOutPending) {
        s_DctOutPending = 0;
        Psyz_MdecRead(s_DctOutBuf, s_DctOutWords);
        if (s_DctOutCb) {
            s_DctOutCb();
        }
    }
    s_DctOutBusy = 0;
}

DecDCCb DecDCToutCallback(DecDCCb func) {
    DecDCCb prev = s_DctOutCb;

    s_DctOutCb = func;
    return prev;
}

// DCT coefficient codes after the first of a block (table B.14), without the
// sign bit that follows each one.
static const struct {
    const char* code;
    u8 run;
    u8 level;
} s_DctCoefs[] = {
    {"11", 0, 1},
    {"011", 1, 1},
    {"0100", 0, 2},
    {"0101", 2, 1},
    {"00101", 0, 3},
    {"00111", 3, 1},
    {"00110", 4, 1},
    {"000110", 1, 2},
    {"000111", 5, 1},
    {"000101", 6, 1},
    {"000100", 7, 1},
    {"0000110", 0, 4},
    {"0000100", 2, 2},
    {"0000111", 8, 1},
    {"0000101", 9, 1},
    {"00100110", 0, 5},
    {"00100001", 0, 6},
    {"00100101", 1, 3},
    {"00100100", 3, 2},
    {"00100111", 10, 1},
    {"00100011", 11, 1},
    {"00100010", 12, 1},
    {"00100000", 13, 1},
    {"0000001010", 0, 7},
    {"0000001100", 1, 4},
    {"0000001011", 2, 3},
    {"0000001111", 4, 2},
    {"0000001001", 5, 2},
    {"0000001110", 14, 1},
    {"0000001101", 15, 1},
    {"0000001000", 16, 1},
    {"000000011101", 0, 8},
    {"000000011000", 0, 9},
    {"000000010011", 0, 10},
    {"000000010000", 0, 11},
    {"000000011011", 1, 5},
    {"000000010100", 2, 4},
    {"000000011100", 3, 3},
    {"000000010010", 4, 3},
    {"000000011110", 6, 2},
    {"000000010101", 7, 2},
    {"000000010001", 8, 2},
    {"000000011111", 17, 1},
    {"000000011010", 18, 1},
    {"000000011001", 19, 1},
    {"000000010111", 20, 1},
    {"000000010110", 21, 1},
    {"0000000011010", 0, 12},
    {"0000000011001", 0, 13},
    {"0000000011000", 0, 14},
    {"0000000010111", 0, 15},
    {"0000000010110", 1, 6},
    {"0000000010101", 1, 7},
    {"0000000010100", 2, 5},
    {"0000000010011", 3, 4},
    {"0000000010010", 5, 3},
    {"0000000010001", 9, 2},
    {"0000000010000", 10, 2},
    {"0000000011111", 22, 1},
    {"0000000011110", 23, 1},
    {"0000000011101", 24, 1},
    {"0000000011100", 25, 1},
    {"0000000011011", 26, 1},
    {"00000000011111", 0, 16},
    {"00000000011110", 0, 17},
    {"00000000011101", 0, 18},
    {"00000000011100", 0, 19},
    {"00000000011011", 0, 20},
    {"00000000011010", 0, 21},
    {"00000000011001", 0, 22},
    {"00000000011000", 0, 23},
    {"00000000010111", 0, 24},
    {"00000000010110", 0, 25},
    {"00000000010101", 0, 26},
    {"00000000010100", 0, 27},
    {"00000000010011", 0, 28},
    {"00000000010010", 0, 29},
    {"00000000010001", 0, 30},
    {"00000000010000", 0, 31},
    {"000000000011000", 0, 32},
    {"000000000010111", 0, 33},
    {"000000000010110", 0, 34},
    {"000000000010101", 0, 35},
    {"000000000010100", 0, 36},
    {"000000000010011", 0, 37},
    {"000000000010010", 0, 38},
    {"000000000010001", 0, 39},
    {"000000000010000", 0, 40},
    {"000000000011111", 1, 8},
    {"000000000011110", 1, 9},
    {"000000000011101", 1, 10},
    {"000000000011100", 1, 11},
    {"000000000011011", 1, 12},
    {"000000000011010", 1, 13},
    {"000000000011001", 1, 14},
    {"0000000000010011", 1, 15},
    {"0000000000010010", 1, 16},
    {"0000000000010001", 1, 17},
    {"0000000000010000", 1, 18},
    {"0000000000010100", 6, 3},
    {"0000000000011010", 11, 2},
    {"0000000000011001", 12, 2},
    {"0000000000011000", 13, 2},
    {"0000000000010111", 14, 2},
    {"0000000000010110", 15, 2},
    {"0000000000010101", 16, 2},
    {"0000000000011111", 27, 1},
    {"0000000000011110", 28, 1},
    {"0000000000011101", 29, 1},
    {"0000000000011100", 30, 1},
    {"0000000000011011", 31, 1},
};

// A table entry: bits 0-4 the code length, sign included; bit 5 end of
// block; bit 6 escape; bit 7 a long code (the first table only: 8 zero bits,
// then the second table by the next 9 bits); bits 16-31 the run-level word.
#define VLC_EOB 0x20
#define VLC_ESCAPE 0x40
#define VLC_LONG 0x80
static u32 s_Vlc1[1 << 13];
static u32 s_Vlc2[1 << 9];

static void VlcFill(u32* table, s32 bits, u32 code, s32 len, u32 entry) {
    u32 i;
    u32 first = code << (bits - len);

    for (i = 0; i < 1U << (bits - len); i++) {
        table[first + i] = entry | len;
    }
}

static void VlcBuild(void) {
    s32 i;
    s32 sign;
    s32 len;
    u32 code;
    u32 value;
    const char* c;

    VlcFill(s_Vlc1, 13, 2, 2, VLC_EOB | 0xFE00 << 16); // 10
    VlcFill(s_Vlc1, 13, 1, 6, VLC_ESCAPE);             // 000001, then 16 bits as they are
    for (i = 0; i < 32; i++) {
        s_Vlc1[i] = VLC_LONG | 8;
    }
    for (i = 0; i < LEN(s_DctCoefs); i++) {
        for (sign = 0; sign < 2; sign++) {
            code = 0;
            for (c = s_DctCoefs[i].code; *c; c++) {
                code = code << 1 | (*c - '0');
            }
            code = code << 1 | sign;
            len = strlen(s_DctCoefs[i].code) + 1;
            value = s_DctCoefs[i].run << 10 | ((sign ? -s_DctCoefs[i].level : s_DctCoefs[i].level) & 0x3FF);
            if (len <= 13) {
                VlcFill(s_Vlc1, 13, code, len, value << 16);
            } else {
                VlcFill(s_Vlc2, 9, code & ((1 << (len - 8)) - 1), len - 8, value << 16);
            }
        }
    }
}

// The bitstream is read as 16-bit little-endian words, each from its top bit.
typedef struct {
    const u16* p;
    u32 window; // the next bits, from bit 31
    s32 count;  // valid bits in window
} VlcBits;

static inline void VlcFillBits(VlcBits* b) {
    while (b->count <= 16) {
        b->window |= (u32)*b->p++ << (16 - b->count);
        b->count += 16;
    }
}

static inline u32 VlcPeek(VlcBits* b, s32 n) { return b->window >> (32 - n); }

static inline void VlcSkip(VlcBits* b, s32 n) {
    b->window <<= n;
    b->count -= n;
    VlcFillBits(b);
}

// Decodes a whole frame (the library's DecDCTvlcSize is never set). The
// bitstream header is four halfwords: the run-level size in words, 0x3800,
// the quantization scale and the version; FF7 has version 1 only. The output
// is the size word, then for each block its DC halfword, the run-level
// halfwords and 0xFE00, then 65 halfwords 0xFE00 as the library writes them.
// The MDEC reads the size word's count of words and no more, so the decode
// stops there on a broken stream.
int DecDCTvlc(u_long* bs, u_long* buf) {
    static s32 built;
    const u16* in = (const u16*)bs;
    u16* out = (u16*)buf;
    u16* end;
    u16* o;
    u32 q;
    u32 e;
    s32 i;
    VlcBits b;

    if (!bs || !buf) {
        return 0;
    }
    if (!built) {
        VlcBuild();
        built = 1;
    }
    if (in[3] >= 3) {
        LOG_ONCE("bitstream version %d not supported", in[3]);
        return -1;
    }
    out[0] = in[0];
    out[1] = in[1];
    q = in[2] << 10;
    end = out + 2 + in[0] * 2;
    o = out + 2;
    b.p = in + 4;
    b.window = 0;
    b.count = 0;
    VlcFillBits(&b);
    for (;;) {
        e = VlcPeek(&b, 10);
        if (e == 0x1FF || o >= end) {
            break; // the end of the frame
        }
        VlcSkip(&b, 10);
        *o++ = q | e;
        for (;;) {
            e = s_Vlc1[VlcPeek(&b, 13)];
            if (e & VLC_LONG) {
                VlcSkip(&b, 8);
                e = s_Vlc2[VlcPeek(&b, 9)];
            }
            if (!(e & 0x1F)) {
                LOG_ONCE("invalid DCT coefficient code");
                goto done;
            }
            VlcSkip(&b, e & 0x1F);
            if (o >= end) {
                goto done;
            }
            if (e & VLC_ESCAPE) {
                *o++ = VlcPeek(&b, 16);
                VlcSkip(&b, 16);
                continue;
            }
            *o++ = e >> 16;
            if (e & VLC_EOB) {
                break;
            }
        }
    }
done:
    for (i = 0; i < 65; i++) {
        *o++ = 0xFE00;
    }
    return 0;
}

// --- set-up ---

// src/pc/main.c: the disc image named by the .cue file PSY-Z opened, at boot
// and at each disc change. A FILE line names the image; FF7's discs have one
// data track. The first call sets the movie lock; a later one sets it only
// when the new disc has no image.
void NativeMovieInit(const char* cue) {
    static s32 s_Started;
    char line[512];
    char path[1024];
    const char* slash;
    char* q0;
    char* q1;
    FILE* f;

    if (s_Head.bin) {
        fclose(s_Head.bin);
        s_Head.bin = NULL;
    }
    s_Head.skip = getenv("FF7_MOVIE_SKIP") && atoi(getenv("FF7_MOVIE_SKIP")) > 0;
    f = fopen(cue, "r");
    while (f && fgets(line, sizeof(line), f)) {
        if (strncmp(line, "FILE", 4) || !(q0 = strchr(line, '"')) || !(q1 = strchr(q0 + 1, '"'))) {
            continue;
        }
        *q1 = '\0';
        slash = strrchr(cue, '/');
        snprintf(path, sizeof(path), "%.*s%s", slash ? (int)(slash - cue + 1) : 0, cue, q0 + 1);
        s_Head.bin = fopen(path, "rb");
        break;
    }
    if (f) {
        fclose(f);
    }
    if (!s_Head.bin) {
        ERRORF("movies: no disc image in '%s'; movies are skipped", cue);
        s_Head.skip = 1;
    }
    if (!s_Started || s_Head.skip) {
        g_MovieLock = s_Head.skip;
    }
    s_Started = 1;
}

// The field script's movie lock is held natively only with FF7_MOVIE_SKIP,
// without a disc image, or while FF7_BOOT_MOVIE_FAST waits for its movie
// (src/main/cd.c, src/field/field_opcodes.c, src/pc/drive.c).
static s32 s_DriveHold;
void NativeMovieHold(s32 on) { s_DriveHold = on; }
s32 NativeMovieSkip(void) { return s_Head.skip || s_DriveHold; }
