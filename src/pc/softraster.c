// FF7_SOFT_RASTER=1, off by default: every GPU command PSY-Z's GP0 dispatch
// (libgpu.c) hands its renderer also goes to PSY-Z's software rasteriser
// (src/platform/sdl3_software.c), which draws with the PS1 GPU's integer
// rules into a VRAM of its own. The window still shows the GPU renderer's
// frame. NativeVramDump returns the software VRAM in the form of
// Psyz_VideoAllocVramDump (1024 x 512, 8-bit RGB, each 5-bit value shifted
// left by 3), so the frame shots (bgshot.c) save the integer rasteriser's
// pixels in place of the GPU shader's.
//
// The build links the executable with -Wl,--wrap=Draw_<name> for each
// renderer call below: a call from libgpu.c reaches __wrap_Draw_<name>,
// which passes it to both renderers.

#include <psyz/video.h>
#include <stdlib.h>

// PSY-Z's src/platform/rasterizer.h, through its include directory.
#include <../src/platform/rasterizer.h>

static int s_Soft = -1;

static int SoftOn(void) {
    if (s_Soft < 0) {
        const char* v = getenv("FF7_SOFT_RASTER");
        s_Soft = v && *v && *v != '0';
        if (s_Soft) {
            SoftwareRasterizer_Reset();
        }
    }
    return s_Soft;
}

unsigned char* NativeVramDump(int* w, int* h) {
    const u16* vram;
    unsigned char* rgb;
    int i;

    if (!SoftOn()) {
        return Psyz_VideoAllocVramDump(w, h);
    }
    *w = 1024;
    *h = 512;
    rgb = malloc(1024 * 512 * 3);
    if (!rgb) {
        return NULL;
    }
    vram = SoftwareRasterizer_GetVram();
    for (i = 0; i < 1024 * 512; i++) {
        rgb[i * 3 + 0] = (vram[i] & 0x1F) << 3;
        rgb[i * 3 + 1] = ((vram[i] >> 5) & 0x1F) << 3;
        rgb[i * 3 + 2] = ((vram[i] >> 10) & 0x1F) << 3;
    }
    return rgb;
}

void __real_Draw_Reset(void);
void __real_Draw_SetTexpageMode(ParamDrawTexpageMode* p);
void __real_Draw_SetTextureWindow(unsigned int mx, unsigned int my, unsigned int ox, unsigned int oy);
void __real_Draw_SetAreaStart(int x, int y);
void __real_Draw_SetAreaEnd(int x, int y);
void __real_Draw_SetOffset(int x, int y);
int __real_Draw_SetHorizontalGrid(unsigned int s, unsigned int t);
void __real_Draw_SetMask(int a, int b);
void __real_Draw_ClearImage(PS1_RECT* r, u_char red, u_char green, u_char blue);
void __real_Draw_LoadImage(PS1_RECT* r, u_long* p);
void __real_Draw_StoreImage(PS1_RECT* r, u_long* p);
void __real_Draw_MoveImage(PS1_RECT* r, unsigned int x, unsigned int y);
void __real_Draw_ResetBuffer(void);
void __real_Draw_FlushBuffer(void);
int __real_Draw_PushPrim(u_long* packets, int maxLen);

void __wrap_Draw_Reset(void) {
    if (SoftOn()) {
        software_rasterizer.reset();
    }
    __real_Draw_Reset();
}

void __wrap_Draw_SetTexpageMode(ParamDrawTexpageMode* p) {
    if (SoftOn()) {
        software_rasterizer.texpage_mode(p);
    }
    __real_Draw_SetTexpageMode(p);
}

void __wrap_Draw_SetTextureWindow(unsigned int mx, unsigned int my, unsigned int ox, unsigned int oy) {
    if (SoftOn()) {
        software_rasterizer.texture_window(mx, my, ox, oy);
    }
    __real_Draw_SetTextureWindow(mx, my, ox, oy);
}

void __wrap_Draw_SetAreaStart(int x, int y) {
    if (SoftOn()) {
        software_rasterizer.area_start(x, y);
    }
    __real_Draw_SetAreaStart(x, y);
}

void __wrap_Draw_SetAreaEnd(int x, int y) {
    if (SoftOn()) {
        software_rasterizer.area_end(x, y);
    }
    __real_Draw_SetAreaEnd(x, y);
}

void __wrap_Draw_SetOffset(int x, int y) {
    if (SoftOn()) {
        software_rasterizer.offset(x, y);
    }
    __real_Draw_SetOffset(x, y);
}

int __wrap_Draw_SetHorizontalGrid(unsigned int s, unsigned int t) {
    if (SoftOn()) {
        software_rasterizer.horizontal_grid(s, t);
    }
    return __real_Draw_SetHorizontalGrid(s, t);
}

void __wrap_Draw_SetMask(int a, int b) {
    if (SoftOn()) {
        software_rasterizer.mask(a, b);
    }
    __real_Draw_SetMask(a, b);
}

void __wrap_Draw_ClearImage(PS1_RECT* r, u_char red, u_char green, u_char blue) {
    if (SoftOn()) {
        software_rasterizer.clear_image(r, red, green, blue);
    }
    __real_Draw_ClearImage(r, red, green, blue);
}

void __wrap_Draw_LoadImage(PS1_RECT* r, u_long* p) {
    if (SoftOn()) {
        software_rasterizer.load_image(r, p);
    }
    __real_Draw_LoadImage(r, p);
}

// The game reads VRAM from the GPU renderer, as without the option: the
// software VRAM only follows.
void __wrap_Draw_StoreImage(PS1_RECT* r, u_long* p) { __real_Draw_StoreImage(r, p); }

void __wrap_Draw_MoveImage(PS1_RECT* r, unsigned int x, unsigned int y) {
    if (SoftOn()) {
        software_rasterizer.move_image(r, x, y);
    }
    __real_Draw_MoveImage(r, x, y);
}

void __wrap_Draw_ResetBuffer(void) { __real_Draw_ResetBuffer(); }

void __wrap_Draw_FlushBuffer(void) { __real_Draw_FlushBuffer(); }

int __wrap_Draw_PushPrim(u_long* packets, int maxLen) {
    if (SoftOn()) {
        software_rasterizer.push_prim(packets, maxLen);
    }
    return __real_Draw_PushPrim(packets, maxLen);
}
