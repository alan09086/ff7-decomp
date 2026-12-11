//! PSYQ=3.3 CC1=2.6.3
#include "world.h"
#include <libetc.h>
#include <psxsdk/inline_c.h>

s32 WmCreatePacketForModelPart(FieldModelPart* part, s32 nextFree, s32 relocate, s32 modelId);
void WmScaleModelVertexes(FieldModelPart* part, s16 scale, s32 force);
void WmScaleModelAnimations(FieldModelAnimation* animation, s16 scale, s32 force);
void WmUpdatePacketForModelPartWithoutMatrixes(FieldModelPart* part);
void WmScaleModelAll(FieldModelEntry* model, s16 scale, s32 force);
void WmApplyPolyLightingToPacket(FieldModelPart* part, s16 r, s16 g, s16 b);
void WmUpdatePacketForModelPartWithMatrixes(FieldModelPart* part, SVECTOR* side, MATRIX* plane, MATRIX* view);
void WmUpdatePartLighting(FieldModelPart* part);
void WmCalculatePartLighting(FieldModelPart* part, s32 force);

extern SVECTOR D_800C7938[]; // vertex normals

// A screen vertex of the world model workspace (D_800C80BC).
typedef struct {
    /* 0x00 */ u32 sxy;
    /* 0x04 */ u32 sz;
    /* 0x08 */ SVECTOR vec; // the vertex after the first matrix; vz is clamped to one side of z = 0
} WmScreenVertex;           // size:0x10

#ifdef PLATFORM_PSYZ
// src/pc/gte_native.c
void GteNativeLdsxy3(unsigned int sxy0, unsigned int sxy1, unsigned int sxy2);
#ifndef gte_ldsxy3
#define gte_ldsxy3(r0, r1, r2) GteNativeLdsxy3((unsigned int)(r0), (unsigned int)(r1), (unsigned int)(r2))
#endif
#define WM_READ_OTZ(r0) ((r0) = Psyz_GteDataRead(7))
#else
// The SDK forms: the operand registers go to the GTE directly.
#define gte_ldsxy3(r0, r1, r2)                                                                                         \
    __asm__ volatile("mtc2 %0, $12;"                                                                                   \
                     "mtc2 %2, $14;"                                                                                   \
                     "mtc2 %1, $13"                                                                                    \
                     :                                                                                                 \
                     : "r"(r0), "r"(r1), "r"(r2))
#define gte_ldsz3(r0, r1, r2)                                                                                          \
    __asm__ volatile("mtc2 %0, $17;"                                                                                   \
                     "mtc2 %1, $18;"                                                                                   \
                     "mtc2 %2, $19"                                                                                    \
                     :                                                                                                 \
                     : "r"(r0), "r"(r1), "r"(r2))
// OTZ with the nop that the original assembler put after the read.
#define WM_READ_OTZ(r0) __asm__ volatile("mfc2 %0, $7;nop" : "=r"(r0))
#endif

#ifdef PLATFORM_PSYZ
#define WM_LOAD_COLOR_OFFSETS(r, g, b) (Psyz_GteDataWrite(25, r), Psyz_GteDataWrite(26, g), Psyz_GteDataWrite(27, b))
#define WM_STORE_RGB0(dst) (*(u32*)(dst) = Psyz_GteDataRead(20))
#define WM_STORE_RGB1(dst) (*(u32*)(dst) = Psyz_GteDataRead(21))
#else
#define WM_LOAD_COLOR_OFFSETS(r, g, b)                                                                                 \
    __asm__ volatile("mtc2 %0, $25;"                                                                                   \
                     "mtc2 %1, $26;"                                                                                   \
                     "mtc2 %2, $27"                                                                                    \
                     :                                                                                                 \
                     : "r"(r), "r"(g), "r"(b))
#define WM_STORE_RGB0(dst) __asm__ volatile("swc2 $20, 0(%0)" : : "r"(dst) : "memory")
#define WM_STORE_RGB1(dst) __asm__ volatile("swc2 $21, 0(%0)" : : "r"(dst) : "memory")
#endif

#ifdef PLATFORM_PSYZ
#define WM_SET_BACK_COLOR(r, g, b) SetBackColor(r, g, b)
#else
// The SDK form of gte_SetBackColor: it shifts each value left by 4 before the load.
#define WM_SET_BACK_COLOR(r, g, b)                                                                                     \
    __asm__ volatile(                                                                                                  \
        "sll $12, %0, 4;"                                                                                              \
        "sll $13, %1, 4;"                                                                                              \
        "sll $14, %2, 4;"                                                                                              \
        "ctc2 $12, $13;"                                                                                               \
        "ctc2 $13, $14;"                                                                                               \
        "ctc2 $14, $15"                                                                                                \
        :                                                                                                              \
        : "r"(r), "r"(g), "r"(b)                                                                                       \
        : "$12", "$13", "$14")
#endif

s32 WmLoadModelPacketAndScale(FieldModelEntry* model, s32 packet, s32 arg2) {
    FieldModelPart* parts;
    u32 i;

    model->partMatrices = (u8*)packet;
    packet += model->boneCount * 32;
    parts = (FieldModelPart*)(model->partsOffset + (u_long)model->modelData);
    for (i = 0; i < model->partCount; i++) {
        packet = WmCreatePacketForModelPart(&parts[i], packet, 0, arg2);
    }
    WmScaleModelAll(model, (s16)model->scale, 0);
    return packet;
}

s32 WmCreatePacketForModelPart(FieldModelPart* part, s32 nextFree, s32 relocate, s32 modelId) {
    u8* textureFlags;
    u32* polygon;
    u8* cursor;
    u32 buffer;
    u32 i;
    u32 count;
    s32 uOffset;
    s32 vOffset;
    s32 uOffset4;
    s32 vOffset4;
    s32 uOffset8;
    s32 vOffset8;
    u16* texCoords;
    u32* textures;
    POLY_GT4* polyGT4;
    POLY_GT3* polyGT3;
    POLY_FT4* polyFT4;
    POLY_FT3* polyFT3;
    POLY_F3* polyF3;
    POLY_F4* polyF4;
    POLY_G3* polyG3;
    POLY_G4* polyG4;

    textures = (u32*)(part->data + part->texturesOffset);
    texCoords = (u16*)(part->data + part->texCoordsOffset);
    if (relocate) {
        part->data = (u8*)(part + 1);
    }
#ifdef PLATFORM_PSYZ
    // The size in the model file counts PS1 primitives. A native primitive is larger, and the second buffer
    // starts at this size (field_model.c has the same fix).
    buffer = part->polyGT4Count * sizeof(POLY_GT4) + part->polyGT3Count * sizeof(POLY_GT3) +
             part->polyFT4Count * sizeof(POLY_FT4) + part->polyFT3Count * sizeof(POLY_FT3) +
             part->polyF3Count * sizeof(POLY_F3) + part->polyF4Count * sizeof(POLY_F4) +
             part->polyG3Count * sizeof(POLY_G3) + part->polyG4Count * sizeof(POLY_G4);
    if (part->packetBufferSize < buffer) {
        part->packetBufferSize = buffer;
    }
#endif
    part->packets = (u8*)nextFree;
    uOffset4 = (modelId % 4) * 64;
    vOffset4 = (modelId / 4) * 32;
    uOffset8 = (modelId % 8) * 32;
    vOffset8 = (modelId / 8) * 32;

    for (buffer = 0; buffer < 2; buffer++) {
        cursor = (u8*)nextFree;
        textureFlags = part->data + part->textureFlagsOffset;
        if (buffer) {
            cursor += part->packetBufferSize;
        }
        polygon = (u32*)(part->data + part->polygonsOffset);
        count = part->polyGT4Count;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_GT4), polygon += 6) {
            u32 uvIndices;
            u32 texture;
            u32 mode;
            s32 paletteOffset;
            u8 flags;

            polyGT4 = (POLY_GT4*)cursor;
            *(u32*)&polyGT4->r0 = polygon[1];
            *(u32*)&polyGT4->r1 = polygon[2];
            *(u32*)&polyGT4->r2 = polygon[3];
            *(u32*)&polyGT4->r3 = polygon[4];
            uvIndices = polygon[5];
            *(u16*)&polyGT4->u0 = texCoords[uvIndices & 0xFF],
            *(u16*)&polyGT4->u1 = texCoords[(uvIndices & 0xFF00) >> 8],
            *(u16*)&polyGT4->u2 = texCoords[(uvIndices & 0xFF0000) >> 16],
            *(u16*)&polyGT4->u3 = texCoords[uvIndices >> 24];
            flags = *textureFlags++;
            texture = textures[flags & 0xF];
            paletteOffset = (texture & 0x3F) == 2 ? 0 : modelId;
            polyGT4->clut = getClut(((texture >> 16) & 0x3F) * 16, ((texture & 0x7FC00000) >> 22) + paletteOffset);
            polyGT4->tpage =
                getTPage((texture & 0xC0) >> 6, flags >> 5, (texture & 0xF00) >> 2, ((texture >> 12) & 0x1) * 256);
            mode = texture & 0x3F;
            if (mode == 0) {
                uOffset = uOffset4;
                vOffset = vOffset4;
            } else if (mode == 1) {
                uOffset = uOffset8;
                vOffset = vOffset8;
            } else {
                vOffset = 0;
                uOffset = 0;
            }
            setPolyGT4(polyGT4);
            polyGT4->u0 += uOffset;
            polyGT4->v0 += vOffset;
            polyGT4->u1 += uOffset;
            polyGT4->v1 += vOffset;
            polyGT4->u2 += uOffset;
            polyGT4->v2 += vOffset;
            polyGT4->u3 += uOffset;
            polyGT4->v3 += vOffset;
            if (flags & 0x10) {
                setcode(polyGT4, 62);
            }
        }
        count = part->polyGT3Count;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_GT3), polygon += 5) {
            u32 uvIndices;
            u32 texture;
            u32 mode;
            s32 paletteOffset;
            u8 flags;

            polyGT3 = (POLY_GT3*)cursor;
            *(u32*)&polyGT3->r0 = polygon[1];
            *(u32*)&polyGT3->r1 = polygon[2];
            *(u32*)&polyGT3->r2 = polygon[3];
            uvIndices = polygon[4];
            *(u16*)&polyGT3->u0 = texCoords[uvIndices & 0xFF],
            *(u16*)&polyGT3->u1 = texCoords[(uvIndices & 0xFF00) >> 8],
            *(u16*)&polyGT3->u2 = texCoords[(uvIndices & 0xFF0000) >> 16];
            flags = *textureFlags++;
            texture = textures[flags & 0xF];
            paletteOffset = (texture & 0x3F) == 2 ? 0 : modelId;
            polyGT3->clut = getClut(((texture >> 16) & 0x3F) * 16, ((texture & 0x7FC00000) >> 22) + paletteOffset);
            polyGT3->tpage =
                getTPage((texture & 0xC0) >> 6, flags >> 5, (texture & 0xF00) >> 2, ((texture >> 12) & 0x1) * 256);
            mode = texture & 0x3F;
            if (mode == 0) {
                uOffset = uOffset4;
                vOffset = vOffset4;
            } else if (mode == 1) {
                uOffset = uOffset8;
                vOffset = vOffset8;
            } else {
                vOffset = 0;
                uOffset = 0;
            }
            setPolyGT3(polyGT3);
            polyGT3->u0 += uOffset;
            polyGT3->v0 += vOffset;
            polyGT3->u1 += uOffset;
            polyGT3->v1 += vOffset;
            polyGT3->u2 += uOffset;
            polyGT3->v2 += vOffset;
            if (flags & 0x10) {
                setcode(polyGT3, 54);
            }
        }
        count = part->polyFT4Count;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_FT4), polygon += 3) {
            u32 uvIndices;
            u32 texture;
            u32 mode;
            s32 paletteOffset;
            u8 flags;

            polyFT4 = (POLY_FT4*)cursor;
            *(u32*)&polyFT4->r0 = polygon[1];
            uvIndices = polygon[2];
            *(u16*)&polyFT4->u0 = texCoords[uvIndices & 0xFF],
            *(u16*)&polyFT4->u1 = texCoords[(uvIndices & 0xFF00) >> 8],
            *(u16*)&polyFT4->u2 = texCoords[(uvIndices & 0xFF0000) >> 16],
            *(u16*)&polyFT4->u3 = texCoords[uvIndices >> 24];
            flags = *textureFlags++;
            texture = textures[flags & 0xF];
            paletteOffset = (texture & 0x3F) == 2 ? 0 : modelId;
            polyFT4->clut = getClut(((texture >> 16) & 0x3F) * 16, ((texture & 0x7FC00000) >> 22) + paletteOffset);
            polyFT4->tpage =
                getTPage((texture & 0xC0) >> 6, flags >> 5, (texture & 0xF00) >> 2, ((texture >> 12) & 0x1) * 256);
            mode = texture & 0x3F;
            if (mode == 0) {
                uOffset = uOffset4;
                vOffset = vOffset4;
            } else if (mode == 1) {
                uOffset = uOffset8;
                vOffset = vOffset8;
            } else {
                vOffset = 0;
                uOffset = 0;
            }
            setPolyFT4(polyFT4);
            polyFT4->u0 += uOffset;
            polyFT4->v0 += vOffset;
            polyFT4->u1 += uOffset;
            polyFT4->v1 += vOffset;
            polyFT4->u2 += uOffset;
            polyFT4->v2 += vOffset;
            polyFT4->u3 += uOffset;
            polyFT4->v3 += vOffset;
            if (flags & 0x10) {
                setcode(polyFT4, 46);
            }
        }
        count = part->polyFT3Count;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_FT3), polygon += 3) {
            u32 uvIndices;
            u32 texture;
            u32 mode;
            s32 paletteOffset;
            u8 flags;

            polyFT3 = (POLY_FT3*)cursor;
            *(u32*)&polyFT3->r0 = polygon[1];
            uvIndices = polygon[2];
            *(u16*)&polyFT3->u0 = texCoords[uvIndices & 0xFF],
            *(u16*)&polyFT3->u1 = texCoords[(uvIndices & 0xFF00) >> 8],
            *(u16*)&polyFT3->u2 = texCoords[(uvIndices & 0xFF0000) >> 16];
            flags = *textureFlags++;
            texture = textures[flags & 0xF];
            paletteOffset = (texture & 0x3F) == 2 ? 0 : modelId;
            polyFT3->clut = getClut(((texture >> 16) & 0x3F) * 16, ((texture & 0x7FC00000) >> 22) + paletteOffset);
            polyFT3->tpage =
                getTPage((texture & 0xC0) >> 6, flags >> 5, (texture & 0xF00) >> 2, ((texture >> 12) & 0x1) * 256);
            mode = texture & 0x3F;
            if (mode == 0) {
                uOffset = uOffset4;
                vOffset = vOffset4;
            } else if (mode == 1) {
                uOffset = uOffset8;
                vOffset = vOffset8;
            } else {
                vOffset = 0;
                uOffset = 0;
            }
            setPolyFT3(polyFT3);
            polyFT3->u0 += uOffset;
            polyFT3->v0 += vOffset;
            polyFT3->u1 += uOffset;
            polyFT3->v1 += vOffset;
            polyFT3->u2 += uOffset;
            polyFT3->v2 += vOffset;
            if (flags & 0x10) {
                setcode(polyFT3, 38);
            }
        }
        count = part->polyF3Count;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_F3), polygon += 2) {
            polyF3 = (POLY_F3*)cursor;
            *(u32*)&polyF3->r0 = polygon[1];
            setPolyF3(polyF3);
        }
        count = part->polyF4Count;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_F4), polygon += 2) {
            polyF4 = (POLY_F4*)cursor;
            *(u32*)&polyF4->r0 = polygon[1];
            setPolyF4(polyF4);
        }
        count = part->polyG3Count;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_G3), polygon += 4) {
            polyG3 = (POLY_G3*)cursor;
            *(u32*)&polyG3->r0 = polygon[1];
            *(u32*)&polyG3->r1 = polygon[2];
            *(u32*)&polyG3->r2 = polygon[3];
            setPolyG3(polyG3);
        }
        count = part->polyG4Count;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_G4), polygon += 5) {
            polyG4 = (POLY_G4*)cursor;
            *(u32*)&polyG4->r0 = polygon[1];
            *(u32*)&polyG4->r1 = polygon[2];
            *(u32*)&polyG4->r2 = polygon[3];
            *(u32*)&polyG4->r3 = polygon[4];
            setPolyG4(polyG4);
        }
    }
    return nextFree + part->packetBufferSize * 2;
}

void WmLoadTexturesToVram(WorldTextureBlock* block) {
    RECT rect;
    WorldTexture* textures;
    u32 i;
    u32 count;

    count = block->textureCount;
    textures = block->textures;
    for (i = 0; i < count; i++) {
        rect.x = textures[i].x;
        rect.y = textures[i].y;
        rect.w = textures[i].w;
        rect.h = textures[i].h;
        LoadImage(&rect, (u_long*)((u8*)block + textures[i].dataOffset));
    }
}

// Handwritten assembly: the frame is 0x3C bytes, which GCC never emits, and each product column stays in
// registers across the next GTE command. Same code as FieldModelPrepareRender.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/world/nonmatchings/world2", WmUpdateModelPacket2);
#else
void WmUpdateModelPacket2(FieldModelEntry* model) {
    MATRIX* composed = (MATRIX*)getScratchAddr(0);
    MATRIX* matrices = (MATRIX*)model->partMatrices;
    FieldModelPart* part;
    MATRIX* bone;
    u32 i;

    if (!model->flags) {
        return;
    }
    part = (FieldModelPart*)(model->modelData + model->partsOffset);
    for (i = 0; i < model->partCount; i++, part++) {
        if (!part->flags) {
            continue;
        }
        if (model->kawaiType != -1) {
            // The first matrix times the bone's matrix. The original takes the bone's offset from the low 16 bits
            // of the part, flags included.
            bone = (MATRIX*)((u8*)matrices + (((part->boneIndex << 8) | part->flags) >> 3));
            gte_SetRotMatrix(&matrices[0]);
            gte_SetTransMatrix(&matrices[0]);
            gte_ldclmv(&bone->m[0][0]);
            gte_rtir();
            gte_stclmv(&composed->m[0][0]);
            gte_ldclmv(&bone->m[0][1]);
            gte_rtir();
            gte_stclmv(&composed->m[0][1]);
            gte_ldclmv(&bone->m[0][2]);
            gte_rtir();
            gte_stclmv(&composed->m[0][2]);
            gte_ldlv0(bone->t);
            gte_rt();
            gte_stlvl(composed->t);
            gte_SetRotMatrix(composed);
            gte_SetTransMatrix(composed);
        } else {
            bone = &matrices[part->boneIndex];
            gte_SetRotMatrix(bone);
            gte_SetTransMatrix(bone);
        }
        WmUpdatePacketForModelPartWithoutMatrixes(part);
    }
}
#endif

// Hand-written assembly. This is the field copy's equivalent body
// (FieldModelAddToRender), with this file's types and symbols.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/world/nonmatchings/world2", WmUpdatePacketForModelPartWithoutMatrixes);
#else
// Scratchpad entry: one projected vertex, as in FieldModelAddToRender.
typedef struct {
    u32 sxy;
    u32 sz;
} WmPartScreenVertex;

#define WM_MODEL_SCREEN_VERTEX(indices, n) (&screen[((indices) >> ((n) * 8)) & 0xFF])

// Depth of a triangle: the GTE average, scaled by ZSF3.
static u32 WmModelDepth3(WmPartScreenVertex* a, WmPartScreenVertex* b, WmPartScreenVertex* c) {
    u32 otz;

    gte_ldsz3(a->sz, b->sz, c->sz);
    gte_avsz3();
    gte_stotz(&otz);
    return otz;
}

// Depth of a quad: a quarter of the average of the four depths.
static s32 WmModelDepth4(WmPartScreenVertex* a, WmPartScreenVertex* b, WmPartScreenVertex* c, WmPartScreenVertex* d) {
    return (s32)(a->sz + b->sz + c->sz + d->sz) / 16;
}

void WmUpdatePacketForModelPartWithoutMatrixes(FieldModelPart* part) {
    WmPartScreenVertex* screen = (WmPartScreenVertex*)getScratchAddr(2);
    WmPartScreenVertex* out = screen;
    WmPartScreenVertex* a;
    WmPartScreenVertex* b;
    WmPartScreenVertex* c;
    WmPartScreenVertex* d;
    OT_TYPE* ot = D_800C7530;
    SVECTOR* vertex = (SVECTOR*)(part->data + sizeof(u32));
    u32* polygon;
    u8* cursor;
    u32 vertexCount = part->vertexCount;
    u32 groups = (u8)(vertexCount / 3);
    u32 count;
    u32 i;
    POLY_GT4* polyGT4;
    POLY_GT3* polyGT3;
    POLY_FT4* polyFT4;
    POLY_FT3* polyFT3;
    POLY_F3* polyF3;
    POLY_F4* polyF4;
    POLY_G3* polyG3;
    POLY_G4* polyG4;

    for (i = 0; i < groups; i++, vertex += 3, out += 3) {
        gte_ldv3c(vertex);
        gte_rtpt();
        gte_stsxy3(&out[0].sxy, &out[1].sxy, &out[2].sxy);
        gte_stsz3(&out[0].sz, &out[1].sz, &out[2].sz);
    }
    for (i = groups * 3; i < vertexCount; i++, vertex++, out++) {
        gte_ldv0(vertex);
        gte_rtps();
        gte_stsxy(&out->sxy);
        gte_stsz(&out->sz);
    }

    // The polygons follow the vertices. A back-facing polygon keeps its packet out of the ordering table.
    polygon = (u32*)vertex;
    cursor = part->packets;
    if (D_800C752C) {
        cursor += part->packetBufferSize;
    }
    count = part->polyGT4Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_GT4), polygon += 6) {
        polyGT4 = (POLY_GT4*)cursor;
        a = WM_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = WM_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = WM_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = WM_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyGT4->x0 = a->sxy;
        *(u32*)&polyGT4->x1 = b->sxy;
        *(u32*)&polyGT4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyGT4, 0);
            continue;
        }
        *(u32*)&polyGT4->x3 = d->sxy;
        addPrim(&ot[WmModelDepth4(a, b, c, d)], polyGT4);
    }
    count = part->polyGT3Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_GT3), polygon += 5) {
        polyGT3 = (POLY_GT3*)cursor;
        a = WM_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = WM_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = WM_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyGT3->x0 = a->sxy;
        *(u32*)&polyGT3->x1 = b->sxy;
        *(u32*)&polyGT3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyGT3, 0);
            continue;
        }
        addPrim(&ot[WmModelDepth3(a, b, c)], polyGT3);
    }
    count = part->polyFT4Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_FT4), polygon += 3) {
        polyFT4 = (POLY_FT4*)cursor;
        a = WM_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = WM_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = WM_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = WM_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyFT4->x0 = a->sxy;
        *(u32*)&polyFT4->x1 = b->sxy;
        *(u32*)&polyFT4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyFT4, 0);
            continue;
        }
        *(u32*)&polyFT4->x3 = d->sxy;
        addPrim(&ot[WmModelDepth4(a, b, c, d)], polyFT4);
    }
    count = part->polyFT3Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_FT3), polygon += 3) {
        polyFT3 = (POLY_FT3*)cursor;
        a = WM_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = WM_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = WM_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyFT3->x0 = a->sxy;
        *(u32*)&polyFT3->x1 = b->sxy;
        *(u32*)&polyFT3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyFT3, 0);
            continue;
        }
        addPrim(&ot[WmModelDepth3(a, b, c)], polyFT3);
    }
    count = part->polyF3Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_F3), polygon += 2) {
        polyF3 = (POLY_F3*)cursor;
        a = WM_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = WM_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = WM_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyF3->x0 = a->sxy;
        *(u32*)&polyF3->x1 = b->sxy;
        *(u32*)&polyF3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyF3, 0);
            continue;
        }
        addPrim(&ot[WmModelDepth3(a, b, c)], polyF3);
    }
    count = part->polyF4Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_F4), polygon += 2) {
        polyF4 = (POLY_F4*)cursor;
        a = WM_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = WM_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = WM_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = WM_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyF4->x0 = a->sxy;
        *(u32*)&polyF4->x1 = b->sxy;
        *(u32*)&polyF4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyF4, 0);
            continue;
        }
        *(u32*)&polyF4->x3 = d->sxy;
        addPrim(&ot[WmModelDepth4(a, b, c, d)], polyF4);
    }
    count = part->polyG3Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_G3), polygon += 4) {
        polyG3 = (POLY_G3*)cursor;
        a = WM_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = WM_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = WM_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyG3->x0 = a->sxy;
        *(u32*)&polyG3->x1 = b->sxy;
        *(u32*)&polyG3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyG3, 0);
            continue;
        }
        addPrim(&ot[WmModelDepth3(a, b, c)], polyG3);
    }
    count = part->polyG4Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_G4), polygon += 5) {
        polyG4 = (POLY_G4*)cursor;
        a = WM_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = WM_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = WM_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = WM_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyG4->x0 = a->sxy;
        *(u32*)&polyG4->x1 = b->sxy;
        *(u32*)&polyG4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyG4, 0);
            continue;
        }
        *(u32*)&polyG4->x3 = d->sxy;
        addPrim(&ot[WmModelDepth4(a, b, c, d)], polyG4);
    }
}
#undef WM_MODEL_SCREEN_VERTEX
#endif

// Handwritten assembly: it has a `neg` (`sub $v0, $zero, $a3`), which GCC never emits, and drives gpf on raw GTE
// registers. Same routine as FieldModelAnimCalcMtrxs: the opcodes are equal and only the sine table differs, so the
// equivalent body is the field one with this file's names and table.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/world/nonmatchings/world2", WmCalculateBoneMatrixes);
#else
extern s16 D_800C7538[][2]; // sine, cosine by byte angle

// Scratchpad layout of WmCalculateBoneMatrixes.
typedef struct {
    /* 0x00 */ u32 flags; // bit 0: add the animation's translations; bit 1: apply the model's own transform
    /* 0x04 */ u32 unk4[2];
    /* 0x0C */ s16* frameTranslations;
    /* 0x10 */ s16* staticTranslations;
    /* 0x14 */ u32 unk14[3];
    /* 0x20 */ MATRIX matrices[1]; // the root, then one per bone
} WmBoneAnimScratch;

// The animation flags and values of one bone in an animation.
typedef struct {
    u8 flags; // bits 0-2: rotation X, Y, Z is animated; bits 4-6: translation X, Y, Z is animated
    u8 rotation[3];
    u8 translation[3];
    u8 pad;
} WmBoneAnim;

// The rotation for three byte angles. The model's own rotation and a bone's rotation use the same three column
// vectors in a different order, and the model's has one of them negated.
static void WmBoneAnimRotation(MATRIX* local, u32 angleX, u32 angleY, u32 angleZ, s32 isModel) {
    s32 sinX = D_800C7538[angleX][0];
    s32 cosX = D_800C7538[angleX][1];
    s32 sinY = D_800C7538[angleY][0];
    s32 cosY = D_800C7538[angleY][1];
    s32 sinZ = D_800C7538[angleZ][0];
    s32 cosZ = D_800C7538[angleZ][1];
    s32 sinXsinY = (sinX * sinY) >> 12;
    s32 sinXcosY = (sinX * cosY) >> 12;
    s32 column;

    local->m[0][0] = (sinZ * sinXsinY + cosZ * cosY) >> 12;
    local->m[1][0] = (sinZ * cosX) >> 12;
    local->m[2][0] = (sinZ * sinXcosY - cosZ * sinY) >> 12;
    if (isModel) {
        local->m[0][1] = (-cosX * sinY) >> 12;
        local->m[1][1] = sinX;
        local->m[2][1] = (-cosX * cosY) >> 12;
        column = 2;
    } else {
        local->m[0][2] = (cosX * sinY) >> 12;
        local->m[1][2] = -sinX;
        local->m[2][2] = (cosX * cosY) >> 12;
        column = 1;
    }
    local->m[0][column] = (cosZ * sinXsinY - sinZ * cosY) >> 12;
    local->m[1][column] = (cosZ * cosX) >> 12;
    local->m[2][column] = (cosZ * sinXcosY + sinZ * sinY) >> 12;
}

// Multiplies the three columns of local by the GTE rotation matrix.
static void WmBoneRotateColumns(MATRIX* local, MATRIX* out) {
    gte_ldclmv(&local->m[0][0]);
    gte_rtir();
    gte_stclmv(&out->m[0][0]);
    gte_ldclmv(&local->m[0][1]);
    gte_rtir();
    gte_stclmv(&out->m[0][1]);
    gte_ldclmv(&local->m[0][2]);
    gte_rtir();
    gte_stclmv(&out->m[0][2]);
}

void WmCalculateBoneMatrixes(FieldModelEntry* model, MATRIX* matrix, s32 animationId, s32 frame) {
    WmBoneAnimScratch* scratch = (WmBoneAnimScratch*)getScratchAddr(0);
    MATRIX local;
    FieldModelAnimation* animation;
    FieldModelBone* bones;
    WmBoneAnim* boneAnim;
    MATRIX* bone;
    MATRIX* parent;
    MATRIX* partMatrix;
    u8* rotations;
    u32 angles[3];
    u32 index;
    s32 frameCount;
    s32 boneCount;
    s32 i, j;

    if (!model->flags) {
        return;
    }
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    if (scratch->flags & 2) {
        gte_ldlv0(&model->translationX);
        gte_rt();
        gte_stlvl(scratch->matrices[0].t);
        WmBoneAnimRotation(&local, (u8)model->rotationX, (u8)model->rotationY, (u8)model->rotationZ, 1);
        WmBoneRotateColumns(&local, &scratch->matrices[0]);
    } else {
        scratch->matrices[0] = *matrix;
    }

    animation = (FieldModelAnimation*)(model->modelData + model->animationOffset) + animationId;
    scratch->frameTranslations = (s16*)(animation->data + animation->translationOffset) + frame;
    scratch->staticTranslations = (s16*)(animation->data + animation->staticTranslationsOffset);
    rotations = animation->data + animation->rotationOffset + frame;
    boneCount = model->boneCount;
    frameCount = (s16)animation->frameCount;
    boneAnim = (WmBoneAnim*)(animation->data + sizeof(u32));
    bones = (FieldModelBone*)model->modelData;
    for (i = 0; i < boneCount; i++, boneAnim++) {
        bone = &scratch->matrices[i + 1];
        parent = &scratch->matrices[bones[i].parentIndex + 1];
        partMatrix = NULL;
        if (bones[i].hasPart) {
            partMatrix = (MATRIX*)model->partMatrices + i;
        }
        gte_SetRotMatrix(parent);
        gte_SetTransMatrix(parent);
        for (j = 0; j < 3; j++) {
            angles[j] = boneAnim->rotation[j];
            if (boneAnim->flags & (1 << j)) {
                angles[j] = rotations[frameCount * angles[j]];
            }
        }
        WmBoneAnimRotation(&local, angles[0], angles[1], angles[2], 0);
        WmBoneRotateColumns(&local, bone);

        bone->t[0] = 0;
        bone->t[1] = 0;
        bone->t[2] = bones[i].length;
        if (scratch->flags & 1) {
            index = boneAnim->translation[2];
            if (boneAnim->flags & 0x40) {
                bone->t[2] += scratch->frameTranslations[frameCount * index];
            } else if (index != 0xFF) {
                bone->t[2] += scratch->staticTranslations[index];
            }
            index = boneAnim->translation[0];
            if (boneAnim->flags & 0x10) {
                bone->t[0] = scratch->frameTranslations[frameCount * index];
            } else if (index != 0xFF) {
                bone->t[0] = scratch->staticTranslations[index];
            }
            index = boneAnim->translation[1];
            if (boneAnim->flags & 0x20) {
                bone->t[1] = scratch->frameTranslations[frameCount * index];
            } else if (index != 0xFF) {
                bone->t[1] = scratch->staticTranslations[index];
            }
        }
        gte_ldlv0(bone->t);
        gte_rt();
        gte_stlvl(bone->t);
        if (partMatrix) {
            for (j = 0; j < 3; j++) {
                partMatrix->m[j][0] = bone->m[j][0];
                partMatrix->m[j][1] = bone->m[j][1];
                partMatrix->m[j][2] = bone->m[j][2];
                partMatrix->t[j] = bone->t[j];
            }
        }
    }
}
#endif

void WmScaleModelAll(FieldModelEntry* model, s16 scale, s32 force) {
    MATRIX* m;
    SVECTOR* tmp;
    VECTOR* out;
    FieldModelPart* parts;
    FieldModelAnimation* anims;
    u16* raw;
    u8* data;
    u32 i;
    s32 count;

    tmp = (SVECTOR*)getScratchAddr(sizeof(MATRIX) / 4);
    out = (VECTOR*)getScratchAddr((sizeof(MATRIX) + sizeof(SVECTOR)) / 4);
    m = (MATRIX*)getScratchAddr(0);
    parts = (FieldModelPart*)(model->partsOffset + (u_long)model->modelData);
    count = model->partCount;
    for (i = 0; i < count; i++) {
        WmScaleModelVertexes(&parts[i], scale, force);
    }
    m->m[2][2] = m->m[1][1] = m->m[0][0] = scale;
    m->t[0] = m->t[1] = m->t[2] = 0;
    m->m[0][1] = m->m[0][2] = m->m[1][0] = m->m[1][2] = m->m[2][0] = m->m[2][1] = 0;
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    data = model->modelData;
    count = (u8)(model->boneCount / 3);
    raw = (u16*)data;
    for (i = 0; i < count; i++) {
        tmp->vx = raw[i * 6];
        tmp->vy = raw[i * 6 + 2];
        tmp->vz = raw[i * 6 + 4];
        gte_ldv0(tmp);
        gte_rt();
        gte_stlvnl(out);
        raw[i * 6] = out->vx;
        raw[i * 6 + 2] = out->vy;
        raw[i * 6 + 4] = out->vz;
    }
    for (i = count * 3; i < model->boneCount; i++) {
        tmp->vx = raw[i * 2];
        gte_ldv0(tmp);
        gte_rt();
        gte_stlvnl(out);
        raw[i * 2] = out->vx;
    }
    anims = (FieldModelAnimation*)(model->animationOffset + (u_long)model->modelData);
    count = model->animationCount;
    for (i = 0; i < count; i++) {
        WmScaleModelAnimations(&anims[i], scale, force);
    }
}

void WmScaleModelVertexes(FieldModelPart* part, s16 scale, s32 force) {
    MATRIX* m;
    VECTOR* out;
    SVECTOR* verts;
    u32 i;
    u8 count;

    out = (VECTOR*)getScratchAddr(sizeof(MATRIX) / 4);
    m = (MATRIX*)getScratchAddr(0);
    if (!(((WorldPartData*)part->data)->flags & 1) || force) {
        m->m[0][0] = scale;
        m->m[1][1] = scale;
        m->m[2][2] = scale;
        m->t[2] = 0;
        m->t[1] = 0;
        m->t[0] = 0;
        m->m[2][1] = 0;
        m->m[2][0] = 0;
        m->m[1][2] = 0;
        m->m[1][0] = 0;
        m->m[0][2] = 0;
        m->m[0][1] = 0;
        gte_SetRotMatrix(m);
        gte_SetTransMatrix(m);
        verts = ((WorldPartData*)part->data)->verts;
        count = part->vertexCount;
        for (i = 0; i < count; i++) {
            gte_ldv0(&verts[i]);
            gte_rt();
            gte_stlvnl(out);
            verts[i].vx = *(u16*)&out->vx;
            verts[i].vy = *(u16*)&out->vy;
            verts[i].vz = *(u16*)&out->vz;
        }
        ((WorldPartData*)part->data)->flags |= 1;
    }
}

// Same as FieldModelScaleAnimTranslat.
void WmScaleModelAnimations(FieldModelAnimation* animation, s16 scale, s32 force) {
    MATRIX* scaleMatrix = (MATRIX*)getScratchAddr(0);
    // The matrix can be overwritten after it has been loaded into the GTE.
    SVECTOR* input = (SVECTOR*)getScratchAddr(0);
    VECTOR* output = (VECTOR*)getScratchAddr(2);
    u32 frameCount;
    u32 count;
    u32 groups;
    u32 i, j;

    if (!*(u32*)animation->data || force) {
        scaleMatrix->m[0][0] = scale;
        scaleMatrix->m[1][1] = scale;
        scaleMatrix->m[2][2] = scale;
        scaleMatrix->m[0][1] = scaleMatrix->m[0][2] = scaleMatrix->m[1][0] = scaleMatrix->m[1][2] =
            scaleMatrix->m[2][0] = scaleMatrix->m[2][1] = scaleMatrix->t[0] = scaleMatrix->t[1] = scaleMatrix->t[2] = 0;
        gte_SetRotMatrix(scaleMatrix);
        gte_SetTransMatrix(scaleMatrix);
        count = animation->translationCount;
        frameCount = animation->frameCount;
        for (i = 0; i < count; i++) {
            s16* trans = (s16*)(animation->data + animation->translationOffset) + i * frameCount;
            groups = frameCount / 3;
            for (j = 0; j < groups; j++) {
                input->vx = trans[j * 3];
                input->vy = trans[j * 3 + 1];
                input->vz = trans[j * 3 + 2];
                gte_ldv0(input);
                gte_rt();
                gte_stlvnl(output);
                trans[j * 3] = output->vx;
                trans[j * 3 + 1] = output->vy;
                trans[j * 3 + 2] = output->vz;
            }
            for (j = groups * 3; j < frameCount; j++) {
                input->vx = trans[j];
                gte_ldv0(input);
                gte_rt();
                gte_stlvnl(output);
                trans[j] = output->vx;
            }
        }
        count = animation->staticTranslationCount;
        groups = count / 3;
        for (i = 0; i < groups; i++) {
            s16* statics = (s16*)(animation->data + animation->staticTranslationsOffset) + i * 3;
            input->vx = statics[0];
            input->vy = statics[1];
            input->vz = statics[2];
            gte_ldv0(input);
            gte_rt();
            gte_stlvnl(output);
            statics[0] = output->vx;
            statics[1] = output->vy;
            statics[2] = output->vz;
        }
        for (i = groups * 3; i < count; i++) {
            s16* statics = (s16*)(animation->data + animation->staticTranslationsOffset) + i;
            input->vx = *statics;
            gte_ldv0(input);
            gte_rt();
            gte_stlvnl(output);
            *statics = output->vx;
        }
        *(u32*)animation->data = 1;
    }
}

s32 WmApplyModelLightingToPacket(FieldModelEntry* model, u8* light) {
    FieldModelPart* parts;
    u32 i;
    u32 count;
    s16 r;
    s16 g;
    s16 b;
    u8 unused[8];

    count = model->partCount;
    parts = (FieldModelPart*)(model->partsOffset + (u_long)model->modelData);
    r = (light[1] << 8) | light[0];
    g = (light[3] << 8) | light[2];
    b = (light[5] << 8) | light[4];
    *(s32*)0x1F800200 = light[6];
    for (i = 0; i < count; i++) {
        WmApplyPolyLightingToPacket(&parts[i], r, g, b);
    }
    return 1;
}

void WmApplyPolyLightingToPacket(FieldModelPart* part, s16 r, s16 g, s16 b) {
    u8* packets;
    u32* polygons;
    u32 counts;
    u32 count;
    u32 i;
    u32 code;
    s32 rOffset, gOffset, bOffset;

    packets = part->packets;
    polygons = (u32*)(part->data + part->polygonsOffset);
    if (D_800C752C) {
        packets += part->packetBufferSize;
    }
    gte_lddp(16);
    rOffset = r << 4;
    gOffset = g << 4;
    bOffset = b << 4;

    if (*(s32*)getScratchAddr(128) & 1) {
        counts = *(u32*)&part->polyGT4Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 6) {
            POLY_GT4* polyGT4 = (POLY_GT4*)packets;
            code = getcode(polyGT4);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[2]);
            gte_gpl0();
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[3]);
            gte_gpl0();
            WM_STORE_RGB0(&polyGT4->r0);
            WM_STORE_RGB1(&polyGT4->r1);
            gte_strgb(&polyGT4->r2);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[4]);
            gte_gpl0();
            gte_strgb(&polyGT4->r3);
            setcode(polyGT4, code);
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 5) {
            POLY_GT3* polyGT3 = (POLY_GT3*)packets;
            code = getcode(polyGT3);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[2]);
            gte_gpl0();
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[3]);
            gte_gpl0();
            WM_STORE_RGB0(&polyGT3->r0);
            WM_STORE_RGB1(&polyGT3->r1);
            gte_strgb(&polyGT3->r2);
            setcode(polyGT3, code);
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 3) {
            POLY_FT4* polyFT4 = (POLY_FT4*)packets;
            code = getcode(polyFT4);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            gte_strgb(&polyFT4->r0);
            setcode(polyFT4, code);
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 3) {
            POLY_FT3* polyFT3 = (POLY_FT3*)packets;
            code = getcode(polyFT3);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            gte_strgb(&polyFT3->r0);
            setcode(polyFT3, code);
        }

        counts = *(u32*)&part->polyF3Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 2) {
            POLY_F3* polyF3 = (POLY_F3*)packets;
            code = getcode(polyF3);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            gte_strgb(&polyF3->r0);
            setcode(polyF3, code);
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 2) {
            POLY_F4* polyF4 = (POLY_F4*)packets;
            code = getcode(polyF4);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            gte_strgb(&polyF4->r0);
            setcode(polyF4, code);
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 4) {
            POLY_G3* polyG3 = (POLY_G3*)packets;
            code = getcode(polyG3);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[2]);
            gte_gpl0();
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[3]);
            gte_gpl0();
            WM_STORE_RGB0(&polyG3->r0);
            WM_STORE_RGB1(&polyG3->r1);
            gte_strgb(&polyG3->r2);
            setcode(polyG3, code);
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 5) {
            POLY_G4* polyG4 = (POLY_G4*)packets;
            code = getcode(polyG4);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[2]);
            gte_gpl0();
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[3]);
            gte_gpl0();
            WM_STORE_RGB0(&polyG4->r0);
            WM_STORE_RGB1(&polyG4->r1);
            gte_strgb(&polyG4->r2);
            WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[4]);
            gte_gpl0();
            gte_strgb(&polyG4->r3);
            setcode(polyG4, code);
        }

    } else {
        counts = *(u32*)&part->polyGT4Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 6) {
            POLY_GT4* polyGT4 = (POLY_GT4*)packets;
            if (polyGT4->tag << 8) {
                code = getcode(polyGT4);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[2]);
                gte_gpl0();
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[3]);
                gte_gpl0();
                WM_STORE_RGB0(&polyGT4->r0);
                WM_STORE_RGB1(&polyGT4->r1);
                gte_strgb(&polyGT4->r2);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[4]);
                gte_gpl0();
                gte_strgb(&polyGT4->r3);
                setcode(polyGT4, code);
            }
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 5) {
            POLY_GT3* polyGT3 = (POLY_GT3*)packets;
            if (polyGT3->tag << 8) {
                code = getcode(polyGT3);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[2]);
                gte_gpl0();
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[3]);
                gte_gpl0();
                WM_STORE_RGB0(&polyGT3->r0);
                WM_STORE_RGB1(&polyGT3->r1);
                gte_strgb(&polyGT3->r2);
                setcode(polyGT3, code);
            }
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 3) {
            POLY_FT4* polyFT4 = (POLY_FT4*)packets;
            if (polyFT4->tag << 8) {
                code = getcode(polyFT4);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                gte_strgb(&polyFT4->r0);
                setcode(polyFT4, code);
            }
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 3) {
            POLY_FT3* polyFT3 = (POLY_FT3*)packets;
            if (polyFT3->tag << 8) {
                code = getcode(polyFT3);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                gte_strgb(&polyFT3->r0);
                setcode(polyFT3, code);
            }
        }

        counts = *(u32*)&part->polyF3Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 2) {
            POLY_F3* polyF3 = (POLY_F3*)packets;
            if (polyF3->tag << 8) {
                code = getcode(polyF3);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                gte_strgb(&polyF3->r0);
                setcode(polyF3, code);
            }
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 2) {
            POLY_F4* polyF4 = (POLY_F4*)packets;
            if (polyF4->tag << 8) {
                code = getcode(polyF4);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                gte_strgb(&polyF4->r0);
                setcode(polyF4, code);
            }
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 4) {
            POLY_G3* polyG3 = (POLY_G3*)packets;
            if (polyG3->tag << 8) {
                code = getcode(polyG3);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[2]);
                gte_gpl0();
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[3]);
                gte_gpl0();
                WM_STORE_RGB0(&polyG3->r0);
                WM_STORE_RGB1(&polyG3->r1);
                gte_strgb(&polyG3->r2);
                setcode(polyG3, code);
            }
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 5) {
            POLY_G4* polyG4 = (POLY_G4*)packets;
            if (polyG4->tag << 8) {
                code = getcode(polyG4);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[2]);
                gte_gpl0();
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[3]);
                gte_gpl0();
                WM_STORE_RGB0(&polyG4->r0);
                WM_STORE_RGB1(&polyG4->r1);
                gte_strgb(&polyG4->r2);
                WM_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[4]);
                gte_gpl0();
                gte_strgb(&polyG4->r3);
                setcode(polyG4, code);
            }
        }
    }
}

s32 WmCalculateModelLighting(FieldModelEntry* model, u8* params) {
    MATRIX direction;
    MATRIX* partMatrices;
    FieldModelPart* parts;
    u32 i;
    MATRIX* color;
    s32 force;
    u8 unused[56]; // Reserved space in the original stack frame.

    parts = (FieldModelPart*)(model->modelData + model->partsOffset);
    partMatrices = (MATRIX*)model->partMatrices;
    WM_SET_BACK_COLOR((s32)params[0], (s32)params[1], (s32)params[2]);
    color = (MATRIX*)getScratchAddr(128);
    color->m[0][0] = params[3] << 4;
    color->m[1][0] = params[4] << 4;
    color->m[2][0] = params[5] << 4;
    color->m[0][1] = params[6] << 4;
    color->m[1][1] = params[7] << 4;
    color->m[2][1] = params[8] << 4;
    color->m[0][2] = params[9] << 4;
    color->m[1][2] = params[10] << 4;
    color->m[2][2] = params[11] << 4;
    color->t[0] = color->t[1] = color->t[2] = 0;
    gte_SetColorMatrix(color);
    direction.m[0][0] = (s16)((params[13] << 8) | params[12]);
    direction.m[0][1] = (s16)((params[15] << 8) | params[14]);
    direction.m[0][2] = (s16)((params[17] << 8) | params[16]);
    direction.m[1][0] = (s16)((params[19] << 8) | params[18]);
    direction.m[1][1] = (s16)((params[21] << 8) | params[20]);
    direction.m[1][2] = (s16)((params[23] << 8) | params[22]);
    direction.m[2][0] = (s16)((params[25] << 8) | params[24]);
    direction.m[2][1] = (s16)((params[27] << 8) | params[26]);
    direction.m[2][2] = (s16)((params[29] << 8) | params[28]);
    direction.t[0] = direction.t[1] = direction.t[2] = 0;
    force = params[30];
    for (i = 0; i < model->partCount; i++) {
        if (parts[i].flags) {
            MATRIX* light = (MATRIX*)getScratchAddr(136);
            if (model->kawaiType != -1) {
                MATRIX* transformedLight = (MATRIX*)getScratchAddr(144);
                gte_SetRotMatrix(partMatrices);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][0]);
                gte_rtir();
                gte_stclmv(&light->m[0][0]);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][1]);
                gte_rtir();
                gte_stclmv(&light->m[0][1]);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][2]);
                gte_rtir();
                gte_stclmv(&light->m[0][2]);
                gte_SetTransMatrix(partMatrices);
                gte_ldlv0(partMatrices[parts[i].boneIndex].t);
                gte_rt();
                gte_stlvl(light->t);
                gte_SetRotMatrix(&direction);
                gte_ldclmv(&light->m[0][0]);
                gte_rtir();
                gte_stclmv(&transformedLight->m[0][0]);
                gte_ldclmv(&light->m[0][1]);
                gte_rtir();
                gte_stclmv(&transformedLight->m[0][1]);
                gte_ldclmv(&light->m[0][2]);
                gte_rtir();
                gte_stclmv(&transformedLight->m[0][2]);
                gte_SetTransMatrix(&direction);
                gte_ldlv0(light->t);
                gte_rt();
                gte_stlvl(transformedLight->t);
                gte_SetLightMatrix(transformedLight);
            } else {
                gte_SetRotMatrix(&direction);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][0]);
                gte_rtir();
                gte_stclmv(&light->m[0][0]);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][1]);
                gte_rtir();
                gte_stclmv(&light->m[0][1]);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][2]);
                gte_rtir();
                gte_stclmv(&light->m[0][2]);
                gte_SetTransMatrix(&direction);
                gte_ldlv0(partMatrices[parts[i].boneIndex].t);
                gte_rt();
                gte_stlvl(light->t);
                gte_SetLightMatrix(light);
            }
        }
        WmCalculatePartLighting(&parts[i], force);
    }
    return 1;
}

// Lights the stored vertex colours of one part with the GTE: each colour has the index of its normal in the fourth
// byte. Runs once per part unless force is set; bit 1 of the part's data flags marks it done.
void WmCalculatePartLighting(FieldModelPart* part, s32 force) {
    SVECTOR* normals = D_800C7938;
    u8* scratch = (u8*)getScratchAddr(0);
    u8* polygons;
    u32 counts;
    u32 count;
    u32 i;
    u32 j;

    if ((*(u32*)part->data & 2) && !force) {
        return;
    }
    polygons = part->data + part->polygonsOffset;
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, polygons += 24) {
        CVECTOR* colors = (CVECTOR*)polygons;

        for (j = 0; j < 4; j++) {
            gte_ldv0(&normals[polygons[j * 4 + 7]]);
            gte_ldrgb(&colors[j + 1]);
            gte_nccs();
            gte_strgb(scratch);
            polygons[j * 4 + 4] = scratch[0];
            polygons[j * 4 + 5] = scratch[1];
            polygons[j * 4 + 6] = scratch[2];
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, polygons += 20) {
        CVECTOR* colors = (CVECTOR*)polygons;

        for (j = 0; j < 3; j++) {
            gte_ldv0(&normals[polygons[j * 4 + 7]]);
            gte_ldrgb(&colors[j + 1]);
            gte_nccs();
            gte_strgb(scratch);
            polygons[j * 4 + 4] = scratch[0];
            polygons[j * 4 + 5] = scratch[1];
            polygons[j * 4 + 6] = scratch[2];
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, polygons += 12) {
        gte_ldv0(&normals[polygons[7]]);
        gte_ldrgb(&polygons[4]);
        gte_nccs();
        gte_strgb(scratch);
        polygons[4] = scratch[0];
        polygons[5] = scratch[1];
        polygons[6] = scratch[2];
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, polygons += 12) {
        gte_ldv0(&normals[polygons[7]]);
        gte_ldrgb(&polygons[4]);
        gte_nccs();
        gte_strgb(scratch);
        polygons[4] = scratch[0];
        polygons[5] = scratch[1];
        polygons[6] = scratch[2];
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, polygons += 8) {
        gte_ldv0(&normals[polygons[7]]);
        gte_ldrgb(&polygons[4]);
        gte_nccs();
        gte_strgb(scratch);
        polygons[4] = scratch[0];
        polygons[5] = scratch[1];
        polygons[6] = scratch[2];
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, polygons += 8) {
        gte_ldv0(&normals[polygons[7]]);
        gte_ldrgb(&polygons[4]);
        gte_nccs();
        gte_strgb(scratch);
        polygons[4] = scratch[0];
        polygons[5] = scratch[1];
        polygons[6] = scratch[2];
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, polygons += 16) {
        CVECTOR* colors = (CVECTOR*)polygons;

        for (j = 0; j < 3; j++) {
            gte_ldv0(&normals[polygons[j * 4 + 7]]);
            gte_ldrgb(&colors[j + 1]);
            gte_nccs();
            gte_strgb(scratch);
            polygons[j * 4 + 4] = scratch[0];
            polygons[j * 4 + 5] = scratch[1];
            polygons[j * 4 + 6] = scratch[2];
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, polygons += 20) {
        CVECTOR* colors = (CVECTOR*)polygons;

        for (j = 0; j < 4; j++) {
            gte_ldv0(&normals[polygons[j * 4 + 7]]);
            gte_ldrgb(&colors[j + 1]);
            gte_nccs();
            gte_strgb(scratch);
            polygons[j * 4 + 4] = scratch[0];
            polygons[j * 4 + 5] = scratch[1];
            polygons[j * 4 + 6] = scratch[2];
        }
    }
    *(u32*)part->data |= 2;
}

void WmUpdatePartTransparency(FieldModelPart* part, s32 enable) {
    u8* p;
    u32 i;
    u32 buf;
    u32 count;

    for (buf = 0; buf < 2; buf++) {
        p = part->packets;
        if (buf != 0) {
            p += part->packetBufferSize;
        }
        count = part->polyGT4Count;
        for (i = 0; i < count; i++, p += sizeof(POLY_GT4)) {
            setSemiTrans((POLY_GT4*)p, enable);
            setShadeTex((POLY_GT4*)p, enable);
        }
        count = part->polyGT3Count;
        for (i = 0; i < count; i++, p += sizeof(POLY_GT3)) {
            setSemiTrans((POLY_GT3*)p, enable);
            setShadeTex((POLY_GT3*)p, enable);
        }
        count = part->polyFT4Count;
        for (i = 0; i < count; i++, p += sizeof(POLY_FT4)) {
            setSemiTrans((POLY_FT4*)p, enable);
            setShadeTex((POLY_FT4*)p, enable);
        }
        count = part->polyFT3Count;
        for (i = 0; i < count; i++, p += sizeof(POLY_FT3)) {
            setSemiTrans((POLY_FT3*)p, enable);
            setShadeTex((POLY_FT3*)p, enable);
        }
        count = part->polyF3Count;
        for (i = 0; i < count; i++, p += sizeof(POLY_F3)) {
            setSemiTrans((POLY_F3*)p, enable);
            setShadeTex((POLY_F3*)p, enable);
        }
        count = part->polyF4Count;
        for (i = 0; i < count; i++, p += sizeof(POLY_F4)) {
            setSemiTrans((POLY_F4*)p, enable);
            setShadeTex((POLY_F4*)p, enable);
        }
        count = part->polyG3Count;
        for (i = 0; i < count; i++, p += sizeof(POLY_G3)) {
            setSemiTrans((POLY_G3*)p, enable);
            setShadeTex((POLY_G3*)p, enable);
        }
        count = part->polyG4Count;
        for (i = 0; i < count; i++, p += sizeof(POLY_G4)) {
            setSemiTrans((POLY_G4*)p, enable);
            setShadeTex((POLY_G4*)p, enable);
        }
    }
}

// A 16-bit word of an opcode's parameters, low byte first.
#define WM_PARAM16(p, i) ((s16)((((p)[(i) + 1] << 8) & 0xFF00) | (p)[(i)]))

// A mirror plane of the world models: set by WmUpdateModelPacket with 0, used by it with 1.
typedef struct {
    /* 0x00 */ s16 direction[3];
    /* 0x06 */ s16 distance;
    /* 0x08 */ s16 normal[3];
    /* 0x0E */ s16 point[3];
    /* 0x14 */ s16 rotation[3][3]; // turns the z axis onto the normal
    /* 0x26 */ u8 unk26[0x16];
} WmMirrorPlane; // size:0x3C

extern WmMirrorPlane D_800C8100[];

long VectorNormalSS(SVECTOR* v0, SVECTOR* v1);

// gte_CompMatrix of the SDK's gtemac.h: out = a * b, with the translation a * b->t + a->t.
#define WM_COMP_MATRIX(a, b, out)                                                                                      \
    {                                                                                                                  \
        gte_SetRotMatrix(a);                                                                                           \
        gte_ldclmv(b);                                                                                                 \
        gte_rtir();                                                                                                    \
        gte_stclmv(out);                                                                                               \
        gte_ldclmv((u8*)(b) + 2);                                                                                      \
        gte_rtir();                                                                                                    \
        gte_stclmv((u8*)(out) + 2);                                                                                    \
        gte_ldclmv((u8*)(b) + 4);                                                                                      \
        gte_rtir();                                                                                                    \
        gte_stclmv((u8*)(out) + 4);                                                                                    \
        gte_SetTransMatrix(a);                                                                                         \
        gte_ldlv0((u8*)(b) + 20);                                                                                      \
        gte_rt();                                                                                                      \
        gte_stlvl((u8*)(out) + 20);                                                                                    \
    }

// KAWAI-style opcode on world models with a mirror plane (D_800C8100). params[0] 0 sets plane params[1] from
// a direction and a distance: its unit normal, a point on it and the rotation that turns the z axis onto the
// normal. params[0] 1 draws every part of the model through that plane.
s32 WmUpdateModelPacket(FieldModelEntry* model, u8* params) {
    WmMirrorPlane* plane = &D_800C8100[params[1]];

    switch (params[0]) {
    case 0: {
        SVECTOR* in = (SVECTOR*)getScratchAddr(128);
        SVECTOR* normal = (SVECTOR*)getScratchAddr(130);
        SVECTOR* point = (SVECTOR*)getScratchAddr(132);
        SVECTOR* up = (SVECTOR*)getScratchAddr(134);
        SVECTOR* cross = (SVECTOR*)getScratchAddr(136);
        SVECTOR* axis = (SVECTOR*)getScratchAddr(138);
        FieldModelPart* parts;
        u32 i;
        s16 cosine;
        s16 sine;

        plane->direction[0] = WM_PARAM16(params, 2);
        plane->direction[1] = WM_PARAM16(params, 4);
        plane->direction[2] = WM_PARAM16(params, 6);
        plane->distance = WM_PARAM16(params, 8);
        in->vx = plane->direction[0];
        in->vy = plane->direction[1];
        in->vz = plane->direction[2];
        in->pad = 0;
        VectorNormalSS(in, normal);
        plane->normal[0] = normal->vx;
        plane->normal[1] = normal->vy;
        plane->normal[2] = normal->vz;
        if (normal->vz != 0) {
            point->vy = 0;
            point->vx = 0;
            point->vz = (plane->distance << 12) / normal->vz;
        } else if (normal->vy != 0) {
            point->vz = 0;
            point->vx = 0;
            point->vy = (plane->distance << 12) / normal->vy;
        } else if (normal->vx != 0) {
            point->vz = 0;
            point->vy = 0;
            point->vx = (plane->distance << 12) / normal->vx;
        } else {
            return 1;
        }
        plane->point[0] = point->vx;
        plane->point[1] = point->vy;
        plane->point[2] = point->vz;
        up->vx = 0;
        up->vy = 0;
        up->vz = 0x1000;
        cosine = (normal->vx * up->vx + normal->vy * up->vy + normal->vz * up->vz) / 0x1000;
        cross->vx = (normal->vy * up->vz - up->vy * normal->vz) / 0x1000;
        cross->vy = (up->vx * normal->vz - normal->vx * up->vz) / 0x1000;
        cross->vz = (normal->vx * up->vy - up->vx * normal->vy) / 0x1000;
        sine = SquareRoot0(cross->vx * cross->vx + cross->vy * cross->vy + cross->vz * cross->vz);
        VectorNormalSS(cross, axis);
        if (axis->vx == 0 && axis->vy == 0 && axis->vz == 0) {
            plane->rotation[0][0] = 0x1000;
            plane->rotation[0][1] = 0;
            plane->rotation[0][2] = 0;
            plane->rotation[1][0] = 0;
            plane->rotation[1][1] = 0x1000;
            plane->rotation[1][2] = 0;
            plane->rotation[2][0] = 0;
            plane->rotation[2][1] = 0;
            plane->rotation[2][2] = 0x1000;
        } else {
            s32 x = axis->vx;
            s32 y = axis->vy;
            s32 z = axis->vz;
            s32 xx = x * x;
            s32 yy = y * y;
            s32 zz = z * z;
            s32 xy = x * y;
            s32 xz = x * z;
            s32 yz = y * z;
            s32 xs = x * sine;
            s32 ys = y * sine;
            s32 zs = z * sine;
            s32 versine = 0x1000 - cosine;

            plane->rotation[0][0] = (xx + cosine * ((0x1000000 - xx) / 0x1000)) / 0x1000;
            plane->rotation[0][1] = ((xy / 0x1000) * versine - zs) / 0x1000;
            plane->rotation[0][2] = ((xz / 0x1000) * versine + ys) / 0x1000;
            plane->rotation[1][0] = ((xy / 0x1000) * versine + zs) / 0x1000;
            plane->rotation[1][1] = (yy + cosine * ((0x1000000 - yy) / 0x1000)) / 0x1000;
            plane->rotation[1][2] = ((yz / 0x1000) * versine - xs) / 0x1000;
            plane->rotation[2][0] = ((xz / 0x1000) * versine - ys) / 0x1000;
            plane->rotation[2][1] = ((yz / 0x1000) * versine + xs) / 0x1000;
            plane->rotation[2][2] = (zz + cosine * ((0x1000000 - zz) / 0x1000)) / 0x1000;
        }
        parts = (FieldModelPart*)(model->partsOffset + (u_long)model->modelData);
        for (i = 0; i < model->partCount; i++) {
            parts[i].flags = 0;
        }
        return 1;
    }
    case 1: {
        SVECTOR* side = (SVECTOR*)getScratchAddr(128);
        MATRIX* offset = (MATRIX*)getScratchAddr(130);
        MATRIX* rotation = (MATRIX*)getScratchAddr(138);
        MATRIX* inverse = (MATRIX*)getScratchAddr(146);
        MATRIX* toPlane = (MATRIX*)getScratchAddr(154);
        MATRIX* view = (MATRIX*)getScratchAddr(162);
        FieldModelPart* parts;
        MATRIX* bones;
        u32 i;

        parts = (FieldModelPart*)(model->partsOffset + (u_long)model->modelData);
        bones = (MATRIX*)model->partMatrices;
        offset->m[0][0] = offset->m[1][1] = offset->m[2][2] = 0x1000;
        offset->m[0][1] = offset->m[0][2] = offset->m[1][0] = offset->m[1][2] = offset->m[2][0] = offset->m[2][1] =
            offset->t[0] = offset->t[1] = offset->t[2] = 0;
        rotation->t[0] = rotation->t[1] = rotation->t[2] = 0;
        inverse->t[0] = inverse->t[1] = inverse->t[2] = 0;
        side->vx = plane->normal[0];
        side->vy = plane->normal[1];
        side->vz = plane->normal[2];
        side->pad = 0;
        for (i = 0; i < model->partCount; i++) {
            offset->t[0] = -plane->point[0];
            offset->t[1] = -plane->point[1];
            offset->t[2] = -plane->point[2];
            rotation->m[0][0] = plane->rotation[0][0];
            rotation->m[0][1] = plane->rotation[0][1];
            rotation->m[0][2] = plane->rotation[0][2];
            rotation->m[1][0] = plane->rotation[1][0];
            rotation->m[1][1] = plane->rotation[1][1];
            rotation->m[1][2] = plane->rotation[1][2];
            rotation->m[2][0] = plane->rotation[2][0];
            rotation->m[2][1] = plane->rotation[2][1];
            rotation->m[2][2] = plane->rotation[2][2];
            WM_COMP_MATRIX(offset, &bones[parts[i].boneIndex], toPlane);
            WM_COMP_MATRIX(rotation, toPlane, toPlane);
            offset->t[0] = plane->point[0];
            offset->t[1] = plane->point[1];
            offset->t[2] = plane->point[2];
            TransposeMatrix(rotation, inverse);
            WM_COMP_MATRIX(bones, offset, view);
            WM_COMP_MATRIX(view, inverse, view);
            WmUpdatePacketForModelPartWithMatrixes(&parts[i], side, toPlane, view);
        }
        return 0;
    }
    }
    return 1;
}

// Transforms the vertices of a part with the first matrix and clamps their z to one side of z = 0: to z <= 0
// when the vector is (0, 0, -ONE), else to z >= 0. Then it projects them with the second matrix and links each
// front-facing polygon with a vertex off that plane into the ordering table. GT4 and FT4 test four vertices,
// F4 and G4 only the first three.
void WmUpdatePacketForModelPartWithMatrixes(FieldModelPart* part, SVECTOR* side, MATRIX* plane, MATRIX* view) {
    OT_TYPE* ot = D_800C7530;
    WmScreenVertex* screen;
    u32* polygon;
    u8* packets;
    u32 counts;
    u32 count;
    u32 i;
    s32 below;

    gte_SetRotMatrix(plane);
    gte_SetTransMatrix(plane);
    polygon = (u32*)(part->data + 4);
    count = part->vertexCount;
    screen = (WmScreenVertex*)D_800C80BC;
    below = side->vx == 0 && side->vy == 0 && side->vz == -0x1000;
    for (i = 0; i < count; i++) {
        gte_ldv0(polygon);
        gte_rt();
        polygon += 2;
        gte_stsv(&screen[i].vec);
        if (below) {
            if (screen[i].vec.vz > 0) {
                screen[i].vec.vz = 0;
            }
        } else if (screen[i].vec.vz < 0) {
            screen[i].vec.vz = 0;
        }
    }
    gte_SetRotMatrix(view);
    gte_SetTransMatrix(view);
    for (i = 0; i < count; i++) {
        gte_ldv0(&screen[i].vec);
        gte_rtps();
        gte_stsxy(&screen[i].sxy);
        gte_stsz(&screen[i].sz);
    }

    packets = part->packets;
    if (D_800C752C) {
        packets += part->packetBufferSize;
    }

    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygon += 6) {
        POLY_GT4* polyGT4 = (POLY_GT4*)packets;
        WmScreenVertex* a = &screen[polygon[0] & 0xFF];
        WmScreenVertex* b = &screen[(polygon[0] & 0xFF00) >> 8];
        WmScreenVertex* c = &screen[(polygon[0] >> 16) & 0xFF];
        WmScreenVertex* d = &screen[polygon[0] >> 24];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        u32 sxy3 = d->sxy;
        s32 opz;

        gte_ldsxy3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&polyGT4->x0 = sxy0;
        *(u32*)&polyGT4->x1 = sxy1;
        *(u32*)&polyGT4->x2 = sxy2;
        *(u32*)&polyGT4->x3 = sxy3;
        gte_readMAC0(opz);
        if (opz <= 0 || (!a->vec.vz && !b->vec.vz && !c->vec.vz && !d->vec.vz)) {
            setaddr(polyGT4, 0);
        } else {
            addPrim(&ot[(a->sz + b->sz + c->sz + d->sz) >> 4], polyGT4);
        }
    }

    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygon += 5) {
        POLY_GT3* polyGT3 = (POLY_GT3*)packets;
        WmScreenVertex* a = &screen[polygon[0] & 0xFF];
        WmScreenVertex* b = &screen[(polygon[0] & 0xFF00) >> 8];
        WmScreenVertex* c = &screen[(polygon[0] >> 16) & 0xFF];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        s32 opz;

        gte_ldsxy3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&polyGT3->x0 = sxy0;
        *(u32*)&polyGT3->x1 = sxy1;
        *(u32*)&polyGT3->x2 = sxy2;
        gte_readMAC0(opz);
        if (opz <= 0 || (!a->vec.vz && !b->vec.vz && !c->vec.vz)) {
            setaddr(polyGT3, 0);
        } else {
            u32 otz;

            gte_ldsz3(a->sz, b->sz, c->sz);
            gte_avsz3();
            WM_READ_OTZ(otz);
            addPrim(&ot[otz], polyGT3);
        }
    }

    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygon += 3) {
        POLY_FT4* polyFT4 = (POLY_FT4*)packets;
        WmScreenVertex* a = &screen[polygon[0] & 0xFF];
        WmScreenVertex* b = &screen[(polygon[0] & 0xFF00) >> 8];
        WmScreenVertex* c = &screen[(polygon[0] >> 16) & 0xFF];
        WmScreenVertex* d = &screen[polygon[0] >> 24];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        u32 sxy3 = d->sxy;
        s32 opz;

        gte_ldsxy3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&polyFT4->x0 = sxy0;
        *(u32*)&polyFT4->x1 = sxy1;
        *(u32*)&polyFT4->x2 = sxy2;
        *(u32*)&polyFT4->x3 = sxy3;
        gte_readMAC0(opz);
        if (opz <= 0 || (!a->vec.vz && !b->vec.vz && !c->vec.vz && !d->vec.vz)) {
            setaddr(polyFT4, 0);
        } else {
            addPrim(&ot[(a->sz + b->sz + c->sz + d->sz) >> 4], polyFT4);
        }
    }

    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygon += 3) {
        POLY_FT3* polyFT3 = (POLY_FT3*)packets;
        WmScreenVertex* a = &screen[polygon[0] & 0xFF];
        WmScreenVertex* b = &screen[(polygon[0] & 0xFF00) >> 8];
        WmScreenVertex* c = &screen[(polygon[0] >> 16) & 0xFF];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        s32 opz;

        gte_ldsxy3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&polyFT3->x0 = sxy0;
        *(u32*)&polyFT3->x1 = sxy1;
        *(u32*)&polyFT3->x2 = sxy2;
        gte_readMAC0(opz);
        if (opz <= 0 || (!a->vec.vz && !b->vec.vz && !c->vec.vz)) {
            setaddr(polyFT3, 0);
        } else {
            u32 otz;

            gte_ldsz3(a->sz, b->sz, c->sz);
            gte_avsz3();
            WM_READ_OTZ(otz);
            addPrim(&ot[otz], polyFT3);
        }
    }

    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygon += 2) {
        POLY_F3* polyF3 = (POLY_F3*)packets;
        WmScreenVertex* a = &screen[polygon[0] & 0xFF];
        WmScreenVertex* b = &screen[(polygon[0] & 0xFF00) >> 8];
        WmScreenVertex* c = &screen[(polygon[0] >> 16) & 0xFF];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        s32 opz;

        gte_ldsxy3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&polyF3->x0 = sxy0;
        *(u32*)&polyF3->x1 = sxy1;
        *(u32*)&polyF3->x2 = sxy2;
        gte_readMAC0(opz);
        if (opz <= 0 || (!a->vec.vz && !b->vec.vz && !c->vec.vz)) {
            setaddr(polyF3, 0);
        } else {
            u32 otz;

            gte_ldsz3(a->sz, b->sz, c->sz);
            gte_avsz3();
            WM_READ_OTZ(otz);
            addPrim(&ot[otz], polyF3);
        }
    }

    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygon += 2) {
        POLY_F4* polyF4 = (POLY_F4*)packets;
        WmScreenVertex* a = &screen[polygon[0] & 0xFF];
        WmScreenVertex* b = &screen[(polygon[0] & 0xFF00) >> 8];
        WmScreenVertex* c = &screen[(polygon[0] >> 16) & 0xFF];
        WmScreenVertex* d = &screen[polygon[0] >> 24];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        u32 sxy3 = d->sxy;
        s32 opz;

        gte_ldsxy3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&polyF4->x0 = sxy0;
        *(u32*)&polyF4->x1 = sxy1;
        *(u32*)&polyF4->x2 = sxy2;
        *(u32*)&polyF4->x3 = sxy3;
        gte_readMAC0(opz);
        if (opz <= 0 || (!a->vec.vz && !b->vec.vz && !c->vec.vz)) {
            setaddr(polyF4, 0);
        } else {
            addPrim(&ot[(a->sz + b->sz + c->sz + d->sz) >> 4], polyF4);
        }
    }

    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygon += 4) {
        POLY_G3* polyG3 = (POLY_G3*)packets;
        WmScreenVertex* a = &screen[polygon[0] & 0xFF];
        WmScreenVertex* b = &screen[(polygon[0] & 0xFF00) >> 8];
        WmScreenVertex* c = &screen[(polygon[0] >> 16) & 0xFF];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        s32 opz;

        gte_ldsxy3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&polyG3->x0 = sxy0;
        *(u32*)&polyG3->x1 = sxy1;
        *(u32*)&polyG3->x2 = sxy2;
        gte_readMAC0(opz);
        if (opz <= 0 || (!a->vec.vz && !b->vec.vz && !c->vec.vz)) {
            setaddr(polyG3, 0);
        } else {
            u32 otz;

            gte_ldsz3(a->sz, b->sz, c->sz);
            gte_avsz3();
            WM_READ_OTZ(otz);
            addPrim(&ot[otz], polyG3);
        }
    }

    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygon += 5) {
        POLY_G4* polyG4 = (POLY_G4*)packets;
        WmScreenVertex* a = &screen[polygon[0] & 0xFF];
        WmScreenVertex* b = &screen[(polygon[0] & 0xFF00) >> 8];
        WmScreenVertex* c = &screen[(polygon[0] >> 16) & 0xFF];
        WmScreenVertex* d = &screen[polygon[0] >> 24];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        u32 sxy3 = d->sxy;
        s32 opz;

        gte_ldsxy3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&polyG4->x0 = sxy0;
        *(u32*)&polyG4->x1 = sxy1;
        *(u32*)&polyG4->x2 = sxy2;
        *(u32*)&polyG4->x3 = sxy3;
        gte_readMAC0(opz);
        if (opz <= 0 || (!a->vec.vz && !b->vec.vz && !c->vec.vz)) {
            setaddr(polyG4, 0);
        } else {
            addPrim(&ot[(a->sz + b->sz + c->sz + d->sz) >> 4], polyG4);
        }
    }
}

// Loads the light block of a model into the GTE (back colour, colour matrix, light matrix) and lights every part.
// The light matrix of a part is the block's matrix times the matrix of the part's bone.
s32 WmUpdateModelLighting(FieldModelEntry* model, u8* light) {
    MATRIX lightMatrix;
    u8 unused[0x38]; // Never read. The frame holds 0x38 more bytes of locals than the code uses.
    FieldModelPart* parts;
    MATRIX* matrices;
    MATRIX* colorMatrix;
    u32 i;

    parts = (FieldModelPart*)(model->partsOffset + (u_long)model->modelData);
    matrices = (MATRIX*)model->partMatrices;
    WM_SET_BACK_COLOR(light[0], light[1], light[2]);
    colorMatrix = (MATRIX*)getScratchAddr(0x80);
    colorMatrix->m[0][0] = light[3] << 4;
    colorMatrix->m[1][0] = light[4] << 4;
    colorMatrix->m[2][0] = light[5] << 4;
    colorMatrix->m[0][1] = light[6] << 4;
    colorMatrix->m[1][1] = light[7] << 4;
    colorMatrix->m[2][1] = light[8] << 4;
    colorMatrix->m[0][2] = light[9] << 4;
    colorMatrix->m[1][2] = light[10] << 4;
    colorMatrix->m[2][2] = light[11] << 4;
    colorMatrix->t[0] = colorMatrix->t[1] = colorMatrix->t[2] = 0;
    gte_SetColorMatrix(colorMatrix);
    lightMatrix.m[0][0] = (light[13] << 8) | light[12];
    lightMatrix.m[0][1] = (light[15] << 8) | light[14];
    lightMatrix.m[0][2] = (light[17] << 8) | light[16];
    lightMatrix.m[1][0] = (light[19] << 8) | light[18];
    lightMatrix.m[1][1] = (light[21] << 8) | light[20];
    lightMatrix.m[1][2] = (light[23] << 8) | light[22];
    lightMatrix.m[2][0] = (light[25] << 8) | light[24];
    lightMatrix.m[2][1] = (light[27] << 8) | light[26];
    lightMatrix.m[2][2] = (light[29] << 8) | light[28];
    lightMatrix.t[0] = lightMatrix.t[1] = lightMatrix.t[2] = 0;
    for (i = 0; i < model->partCount; i++) {
        if (parts[i].flags) {
            MATRIX* composed = (MATRIX*)getScratchAddr(0x88);

            gte_SetRotMatrix(&lightMatrix);
            gte_ldclmv(&matrices[parts[i].boneIndex].m[0][0]);
            gte_rtir();
            gte_stclmv(&composed->m[0][0]);
            gte_ldclmv(&matrices[parts[i].boneIndex].m[0][1]);
            gte_rtir();
            gte_stclmv(&composed->m[0][1]);
            gte_ldclmv(&matrices[parts[i].boneIndex].m[0][2]);
            gte_rtir();
            gte_stclmv(&composed->m[0][2]);
            gte_SetTransMatrix(&lightMatrix);
            gte_ldlv0(matrices[parts[i].boneIndex].t);
            gte_rt();
            gte_stlvl(composed->t);
            gte_SetLightMatrix(composed);
        }
        WmUpdatePartLighting(&parts[i]);
    }
    return 1;
}

// Lights the vertex colours of one part into the packets of the current buffer. A packet with an empty tag is
// skipped. The colour store overwrites the code byte, so each packet gets its code back.
void WmUpdatePartLighting(FieldModelPart* part) {
    SVECTOR* normals = D_800C7938;
    u8* polygons;
    u8* packets;
    u32 counts;
    u32 count;
    u32 i;
    u32 j;

    polygons = part->data + part->polygonsOffset;
    packets = part->packets;
    if (D_800C752C) {
        packets += part->packetBufferSize;
    }
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 0x18) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag contains both the link and length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            CVECTOR* colors = (CVECTOR*)polygons;
            u32 code = getcode(packets);
            u8* rgb;

#ifdef PLATFORM_PSYZ
            for (j = 0, rgb = &((P_TAG*)packets)->r0; j < 4; j++) {
#else
            for (j = 0, rgb = &packets[4]; j < 4; j++) {
#endif
                gte_ldv0(&normals[polygons[j * 4 + 7]]);
                gte_ldrgb(&colors[j + 1]);
                gte_nccs();
                gte_strgb(rgb);
                rgb += 12;
            }
            setcode(packets, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 0x14) {
#ifdef PLATFORM_PSYZ
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            CVECTOR* colors = (CVECTOR*)polygons;
            u32 code = getcode(packets);
            u8* rgb;

#ifdef PLATFORM_PSYZ
            for (j = 0, rgb = &((P_TAG*)packets)->r0; j < 3; j++) {
#else
            for (j = 0, rgb = &packets[4]; j < 3; j++) {
#endif
                gte_ldv0(&normals[polygons[j * 4 + 7]]);
                gte_ldrgb(&colors[j + 1]);
                gte_nccs();
                gte_strgb(rgb);
                rgb += 12;
            }
            setcode(packets, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 0xC) {
#ifdef PLATFORM_PSYZ
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            u32 code = getcode(packets);
#ifdef PLATFORM_PSYZ
            u8* rgb = &((P_TAG*)packets)->r0;
#else
            u8* rgb = &packets[4];
#endif

            gte_ldv0(&normals[polygons[7]]);
            gte_ldrgb(&polygons[4]);
            gte_nccs();
            gte_strgb(rgb);
            setcode(packets, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 0xC) {
#ifdef PLATFORM_PSYZ
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            u32 code = getcode(packets);
#ifdef PLATFORM_PSYZ
            u8* rgb = &((P_TAG*)packets)->r0;
#else
            u8* rgb = &packets[4];
#endif

            gte_ldv0(&normals[polygons[7]]);
            gte_ldrgb(&polygons[4]);
            gte_nccs();
            gte_strgb(rgb);
            setcode(packets, code);
        }
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 8) {
#ifdef PLATFORM_PSYZ
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            u32 code = getcode(packets);
#ifdef PLATFORM_PSYZ
            u8* rgb = &((P_TAG*)packets)->r0;
#else
            u8* rgb = &packets[4];
#endif

            gte_ldv0(&normals[polygons[7]]);
            gte_ldrgb(&polygons[4]);
            gte_nccs();
            gte_strgb(rgb);
            setcode(packets, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 8) {
#ifdef PLATFORM_PSYZ
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            u32 code = getcode(packets);
#ifdef PLATFORM_PSYZ
            u8* rgb = &((P_TAG*)packets)->r0;
#else
            u8* rgb = &packets[4];
#endif

            gte_ldv0(&normals[polygons[7]]);
            gte_ldrgb(&polygons[4]);
            gte_nccs();
            gte_strgb(rgb);
            setcode(packets, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 0x10) {
#ifdef PLATFORM_PSYZ
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            CVECTOR* colors = (CVECTOR*)polygons;
            u32 code = getcode(packets);
            u8* rgb;

#ifdef PLATFORM_PSYZ
            for (j = 0, rgb = &((P_TAG*)packets)->r0; j < 3; j++) {
#else
            for (j = 0, rgb = &packets[4]; j < 3; j++) {
#endif
                gte_ldv0(&normals[polygons[j * 4 + 7]]);
                gte_ldrgb(&colors[j + 1]);
                gte_nccs();
                gte_strgb(rgb);
                rgb += 8;
            }
            setcode(packets, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 0x14) {
#ifdef PLATFORM_PSYZ
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            CVECTOR* colors = (CVECTOR*)polygons;
            u32 code = getcode(packets);
            u8* rgb;

#ifdef PLATFORM_PSYZ
            for (j = 0, rgb = &((P_TAG*)packets)->r0; j < 4; j++) {
#else
            for (j = 0, rgb = &packets[4]; j < 4; j++) {
#endif
                gte_ldv0(&normals[polygons[j * 4 + 7]]);
                gte_ldrgb(&colors[j + 1]);
                gte_nccs();
                gte_strgb(rgb);
                rgb += 8;
            }
            setcode(packets, code);
        }
    }
}

s32 WmGetModelTotalRenderPacketSize(FieldModelEntry* model) {
    FieldModelPart* part;
    u32 i;
    s32 size;

    size = model->boneCount * 32;
    part = (FieldModelPart*)(model->partsOffset + (u_long)model->modelData);
    for (i = 0; i < model->partCount; i++) {
#ifdef PLATFORM_PSYZ
        // WmCreatePacketForModelPart grows each buffer for native tags.
        s32 nativeSize = part->polyGT4Count * sizeof(POLY_GT4) + part->polyGT3Count * sizeof(POLY_GT3) +
                         part->polyFT4Count * sizeof(POLY_FT4) + part->polyFT3Count * sizeof(POLY_FT3) +
                         part->polyF3Count * sizeof(POLY_F3) + part->polyF4Count * sizeof(POLY_F4) +
                         part->polyG3Count * sizeof(POLY_G3) + part->polyG4Count * sizeof(POLY_G4);
        size += (part->packetBufferSize > nativeSize ? part->packetBufferSize : nativeSize) * 2;
#else
        size += part->packetBufferSize * 2;
#endif
        part++;
    }
    return size;
}
