//! PSYQ=3.6 CC1=2.6.3
#include "chocobo_private.h"
#include "libetc.h"
#include <libgte.h>
#include <libgpu.h>
#include <psxsdk/inline_c.h>
#include "sincos.h"

typedef struct {
    /* 0x0 */ s16 value;
    /* 0x2 */ u8 unk2[0x2];
} ChocoboModelValue; // size:0x4

void func_800AE7D4(ChocoboModelPart* part);

u8* ChocoboModelSetupParts(ChocoboModel* model, u8* buf, s32 arg2) {
    ChocoboModelPart* parts;
    u32 i;

    model->unk20 = buf;
    buf += model->unk2 * sizeof(ChocoboModelPart);
    parts = (ChocoboModelPart*)(model->partsOffset + (u_long)model->data);
    for (i = 0; i < model->nParts; i++) {
        buf = func_800AD9D8(&parts[i], buf, 0, arg2);
    }
    func_800AF9E4(model, model->unk16, 0);
    return buf;
}

u8* func_800AD9D8(ChocoboModelPart* part, u8* nextFree, s32 relocate, s32 modelId) {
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

    textures = (u32*)((u8*)part->verts + part->texturesOffset);
    texCoords = (u16*)((u8*)part->verts + part->texCoordsOffset);
    if (relocate) {
        part->verts = (ChocoboPartVerts*)(part + 1);
    }
    part->prims = nextFree;
    uOffset4 = (modelId % 4) * 64;
    vOffset4 = (modelId / 4) * 32;
    uOffset8 = (modelId % 8) * 32;
    vOffset8 = (modelId / 8) * 32;

    for (buffer = 0; buffer < 2; buffer++) {
        cursor = nextFree;
        textureFlags = (u8*)part->verts + part->textureFlagsOffset;
        if (buffer) {
            cursor += CHOCOBO_PART_PRIMS_SIZE(*part);
        }
        polygon = (u32*)((u8*)part->verts + part->polygonsOffset);
        count = part->nGT4;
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
            *(u16*)&polyGT4->u0 = texCoords[uvIndices & 0xFF];
            *(u16*)&polyGT4->u1 = texCoords[(uvIndices & 0xFF00) >> 8];
            *(u16*)&polyGT4->u2 = texCoords[(uvIndices & 0xFF0000) >> 16];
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
        count = part->nGT3;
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
            *(u16*)&polyGT3->u0 = texCoords[uvIndices & 0xFF];
            *(u16*)&polyGT3->u1 = texCoords[(uvIndices & 0xFF00) >> 8];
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
        count = part->nFT4;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_FT4), polygon += 3) {
            u32 uvIndices;
            u32 texture;
            u32 mode;
            s32 paletteOffset;
            u8 flags;

            polyFT4 = (POLY_FT4*)cursor;
            *(u32*)&polyFT4->r0 = polygon[1];
            uvIndices = polygon[2];
            *(u16*)&polyFT4->u0 = texCoords[uvIndices & 0xFF];
            *(u16*)&polyFT4->u1 = texCoords[(uvIndices & 0xFF00) >> 8];
            *(u16*)&polyFT4->u2 = texCoords[(uvIndices & 0xFF0000) >> 16];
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
        count = part->nFT3;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_FT3), polygon += 3) {
            u32 uvIndices;
            u32 texture;
            u32 mode;
            s32 paletteOffset;
            u8 flags;

            polyFT3 = (POLY_FT3*)cursor;
            *(u32*)&polyFT3->r0 = polygon[1];
            uvIndices = polygon[2];
            *(u16*)&polyFT3->u0 = texCoords[uvIndices & 0xFF];
            *(u16*)&polyFT3->u1 = texCoords[(uvIndices & 0xFF00) >> 8];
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
        count = part->nF3;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_F3), polygon += 2) {
            polyF3 = (POLY_F3*)cursor;
            *(u32*)&polyF3->r0 = polygon[1];
            setPolyF3(polyF3);
        }
        count = part->nF4;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_F4), polygon += 2) {
            polyF4 = (POLY_F4*)cursor;
            *(u32*)&polyF4->r0 = polygon[1];
            setPolyF4(polyF4);
        }
        count = part->nG3;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_G3), polygon += 4) {
            polyG3 = (POLY_G3*)cursor;
            *(u32*)&polyG3->r0 = polygon[1];
            *(u32*)&polyG3->r1 = polygon[2];
            *(u32*)&polyG3->r2 = polygon[3];
            setPolyG3(polyG3);
        }
        count = part->nG4;
        for (i = 0; i < count; i++, cursor += sizeof(POLY_G4), polygon += 5) {
            polyG4 = (POLY_G4*)cursor;
            *(u32*)&polyG4->r0 = polygon[1];
            *(u32*)&polyG4->r1 = polygon[2];
            *(u32*)&polyG4->r2 = polygon[3];
            *(u32*)&polyG4->r3 = polygon[4];
            setPolyG4(polyG4);
        }
    }
    return nextFree + CHOCOBO_PART_PRIMS_SIZE(*part) * 2;
}

// Equivalent body, not a match. The original is hand-written assembly: its frame is 0x3C bytes, which GCC
// never emits, and it holds each product column in registers across the next GTE command. It is the routine
// that src/field/field_model.c has as FieldModelPrepareRender.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/mini/chocobo/nonmatchings/chocobo_model", func_800AE534);
#else
void func_800AE534(ChocoboModel* model) {
    MATRIX* composed = (MATRIX*)getScratchAddr(0);
    MATRIX* matrices = (MATRIX*)model->unk20;
    ChocoboModelPart* part;
    MATRIX* bone;
    u32 i;

    if (!model->unk0[0]) {
        return;
    }
    part = (ChocoboModelPart*)(model->partsOffset + (u_long)model->data);
    for (i = 0; i < model->nParts; i++, part++) {
        if (!part->unk0[0]) {
            continue;
        }
        if ((s8)model->unk0[1] != -1) {
            // The first matrix times the part's matrix. The original takes the offset of the part's matrix from
            // the low 16 bits of the part, the first byte included.
            bone = (MATRIX*)((u8*)matrices + (((part->unk0[1] << 8) | part->unk0[0]) >> 3));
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
            bone = &matrices[part->unk0[1]];
            gte_SetRotMatrix(bone);
            gte_SetTransMatrix(bone);
        }
        func_800AE7D4(part);
    }
}
#endif

// Hand-written assembly. This is the field copy's equivalent body
// (FieldModelAddToRender), with this file's types and symbols.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/mini/chocobo/nonmatchings/chocobo_model", func_800AE7D4);
#else
// Scratchpad entry: one projected vertex, as in FieldModelAddToRender.
typedef struct {
    u32 sxy;
    u32 sz;
} ChocoboModelScreenVertex;

#define CHOCOBO_MODEL_SCREEN_VERTEX(indices, n) (&screen[((indices) >> ((n) * 8)) & 0xFF])

// Depth of a triangle: the GTE average, scaled by ZSF3.
static u32 ChocoboModelDepth3(ChocoboModelScreenVertex* a, ChocoboModelScreenVertex* b, ChocoboModelScreenVertex* c) {
    u32 otz;

    gte_ldsz3(a->sz, b->sz, c->sz);
    gte_avsz3();
    gte_stotz(&otz);
    return otz;
}

// Depth of a quad: a quarter of the average of the four depths.
static s32 ChocoboModelDepth4(ChocoboModelScreenVertex* a, ChocoboModelScreenVertex* b, ChocoboModelScreenVertex* c,
                              ChocoboModelScreenVertex* d) {
    return (s32)(a->sz + b->sz + c->sz + d->sz) / 16;
}

void func_800AE7D4(ChocoboModelPart* part) {
    ChocoboModelScreenVertex* screen = (ChocoboModelScreenVertex*)getScratchAddr(2);
    ChocoboModelScreenVertex* out = screen;
    ChocoboModelScreenVertex* a;
    ChocoboModelScreenVertex* b;
    ChocoboModelScreenVertex* c;
    ChocoboModelScreenVertex* d;
    OT_TYPE* ot = D_800B66CC.cur->ot;
    SVECTOR* vertex = part->verts->verts;
    u32* polygon;
    u8* cursor;
    u32 vertexCount = part->nVerts;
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
    cursor = part->prims;
    if (D_800B66CC.index) {
        cursor += CHOCOBO_PART_PRIMS_SIZE(*part);
    }
    count = part->nGT4;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_GT4), polygon += 6) {
        polyGT4 = (POLY_GT4*)cursor;
        a = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyGT4->x0 = a->sxy;
        *(u32*)&polyGT4->x1 = b->sxy;
        *(u32*)&polyGT4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyGT4, 0);
            continue;
        }
        *(u32*)&polyGT4->x3 = d->sxy;
        addPrim(&ot[ChocoboModelDepth4(a, b, c, d)], polyGT4);
    }
    count = part->nGT3;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_GT3), polygon += 5) {
        polyGT3 = (POLY_GT3*)cursor;
        a = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyGT3->x0 = a->sxy;
        *(u32*)&polyGT3->x1 = b->sxy;
        *(u32*)&polyGT3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyGT3, 0);
            continue;
        }
        addPrim(&ot[ChocoboModelDepth3(a, b, c)], polyGT3);
    }
    count = part->nFT4;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_FT4), polygon += 3) {
        polyFT4 = (POLY_FT4*)cursor;
        a = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyFT4->x0 = a->sxy;
        *(u32*)&polyFT4->x1 = b->sxy;
        *(u32*)&polyFT4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyFT4, 0);
            continue;
        }
        *(u32*)&polyFT4->x3 = d->sxy;
        addPrim(&ot[ChocoboModelDepth4(a, b, c, d)], polyFT4);
    }
    count = part->nFT3;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_FT3), polygon += 3) {
        polyFT3 = (POLY_FT3*)cursor;
        a = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyFT3->x0 = a->sxy;
        *(u32*)&polyFT3->x1 = b->sxy;
        *(u32*)&polyFT3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyFT3, 0);
            continue;
        }
        addPrim(&ot[ChocoboModelDepth3(a, b, c)], polyFT3);
    }
    count = part->nF3;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_F3), polygon += 2) {
        polyF3 = (POLY_F3*)cursor;
        a = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyF3->x0 = a->sxy;
        *(u32*)&polyF3->x1 = b->sxy;
        *(u32*)&polyF3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyF3, 0);
            continue;
        }
        addPrim(&ot[ChocoboModelDepth3(a, b, c)], polyF3);
    }
    count = part->nF4;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_F4), polygon += 2) {
        polyF4 = (POLY_F4*)cursor;
        a = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyF4->x0 = a->sxy;
        *(u32*)&polyF4->x1 = b->sxy;
        *(u32*)&polyF4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyF4, 0);
            continue;
        }
        *(u32*)&polyF4->x3 = d->sxy;
        addPrim(&ot[ChocoboModelDepth4(a, b, c, d)], polyF4);
    }
    count = part->nG3;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_G3), polygon += 4) {
        polyG3 = (POLY_G3*)cursor;
        a = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyG3->x0 = a->sxy;
        *(u32*)&polyG3->x1 = b->sxy;
        *(u32*)&polyG3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyG3, 0);
            continue;
        }
        addPrim(&ot[ChocoboModelDepth3(a, b, c)], polyG3);
    }
    count = part->nG4;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_G4), polygon += 5) {
        polyG4 = (POLY_G4*)cursor;
        a = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = CHOCOBO_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyG4->x0 = a->sxy;
        *(u32*)&polyG4->x1 = b->sxy;
        *(u32*)&polyG4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyG4, 0);
            continue;
        }
        *(u32*)&polyG4->x3 = d->sxy;
        addPrim(&ot[ChocoboModelDepth4(a, b, c, d)], polyG4);
    }
}
#undef CHOCOBO_MODEL_SCREEN_VERTEX
#endif

// Equivalent body, not a match. The original is hand-written assembly: it builds each rotation with gpf and
// gpl on raw GTE registers and stores the columns between the commands, and it has a `sub`, an instruction GCC
// never emits. It is the routine that src/field/field_model.c has as FieldModelAnimCalcMtrxs; the body is the
// same, with this file's model type and sine table.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/mini/chocobo/nonmatchings/chocobo_model", func_800AF11C);
#else
// The animation flags and values of one bone in an animation.
typedef struct {
    u8 flags; // bits 0-2: rotation X, Y, Z is animated; bits 4-6: translation X, Y, Z is animated
    u8 rotation[3];
    u8 translation[3];
    u8 pad;
} ChocoboBoneAnim;

// Scratchpad layout of func_800AF11C.
typedef struct {
    /* 0x00 */ u32 flags; // bit 0: add the animation's translations; bit 1: apply the model's own transform
    /* 0x04 */ u32 unk4[2];
    /* 0x0C */ s16* frameTranslations;
    /* 0x10 */ s16* staticTranslations;
    /* 0x14 */ u32 unk14[3];
    /* 0x20 */ MATRIX matrices[1]; // the root, then one per bone
} ChocoboAnimScratch;

// The rotation for three byte angles. The model's own rotation and a bone's rotation use the same three column
// vectors in a different order, and the model's has one of them negated.
static void ChocoboModelAnimRotation(MATRIX* local, u32 angleX, u32 angleY, u32 angleZ, s32 isModel) {
    s32 sinX = D_800B67B8[angleX][0];
    s32 cosX = D_800B67B8[angleX][1];
    s32 sinY = D_800B67B8[angleY][0];
    s32 cosY = D_800B67B8[angleY][1];
    s32 sinZ = D_800B67B8[angleZ][0];
    s32 cosZ = D_800B67B8[angleZ][1];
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
static void ChocoboModelRotateColumns(MATRIX* local, MATRIX* out) {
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

void func_800AF11C(ChocoboModel* model, MATRIX* matrix, s32 animationId, s32 frame) {
    ChocoboAnimScratch* scratch = (ChocoboAnimScratch*)getScratchAddr(0);
    MATRIX local;
    FieldModelAnimation* animation;
    FieldModelBone* bones;
    ChocoboBoneAnim* boneAnim;
    MATRIX* bone;
    MATRIX* parent;
    MATRIX* partMatrix;
    u8* rotations;
    u32 angles[3];
    u32 index;
    s32 frameCount;
    s32 boneCount;
    s32 i, j;

    if (!model->unk0[0]) {
        return;
    }
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    if (scratch->flags & 2) {
        gte_ldlv0(&model->x);
        gte_rt();
        gte_stlvl(scratch->matrices[0].t);
        ChocoboModelAnimRotation(&local, model->r, model->g, model->b, 1);
        ChocoboModelRotateColumns(&local, &scratch->matrices[0]);
    } else {
        scratch->matrices[0] = *matrix;
    }

    animation = (FieldModelAnimation*)(model->data + model->animOffset) + animationId;
    scratch->frameTranslations = (s16*)(animation->data + animation->translationOffset) + frame;
    scratch->staticTranslations = (s16*)(animation->data + animation->staticTranslationsOffset);
    rotations = animation->data + animation->rotationOffset + frame;
    boneCount = model->unk2;
    frameCount = (s16)animation->frameCount;
    boneAnim = (ChocoboBoneAnim*)(animation->data + sizeof(u32));
    bones = (FieldModelBone*)model->data;
    for (i = 0; i < boneCount; i++, boneAnim++) {
        bone = &scratch->matrices[i + 1];
        parent = &scratch->matrices[bones[i].parentIndex + 1];
        partMatrix = NULL;
        if (bones[i].hasPart) {
            partMatrix = (MATRIX*)model->unk20 + i;
        }
        gte_SetRotMatrix(parent);
        gte_SetTransMatrix(parent);
        for (j = 0; j < 3; j++) {
            angles[j] = boneAnim->rotation[j];
            if (boneAnim->flags & (1 << j)) {
                angles[j] = rotations[frameCount * angles[j]];
            }
        }
        ChocoboModelAnimRotation(&local, angles[0], angles[1], angles[2], 0);
        ChocoboModelRotateColumns(&local, bone);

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

void func_800AF9E4(ChocoboModel* model, s16 scale, s32 force) {
    MATRIX* m;
    SVECTOR* in;
    s16* out;
    ChocoboModelPart* parts;
    ChocoboModelAnim* anims;
    ChocoboModelValue* values;
    u32 i;
    u32 n;

    m = (MATRIX*)getScratchAddr(0);
    in = (SVECTOR*)(m + 1);
    out = (s16*)(in + 1);
    parts = (ChocoboModelPart*)(model->partsOffset + (u_long)model->data);
    n = model->nParts;
    for (i = 0; i < n; i++) {
        ChocoboScalePartVerts(&parts[i], scale, force);
    }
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
    n = model->unk2 / 3;
    values = (ChocoboModelValue*)model->data;
    for (i = 0; i < n; i++) {
        in->vx = values[i * 3].value;
        in->vy = values[i * 3 + 1].value;
        in->vz = values[i * 3 + 2].value;
        gte_ldv0(in);
        gte_rt();
        gte_stlvnl(out);
        values[i * 3].value = out[0];
        values[i * 3 + 1].value = out[2];
        values[i * 3 + 2].value = out[4];
    }
    for (i = n * 3; i < model->unk2; i++) {
        in->vx = values[i].value;
        gte_ldv0(in);
        gte_rt();
        gte_stlvnl(out);
        values[i].value = out[0];
    }
    anims = (ChocoboModelAnim*)(model->animOffset + (u_long)model->data);
    n = model->nAnims;
    for (i = 0; i < n; i++) {
        func_800AFDBC(&anims[i], scale, force);
    }
}

void ChocoboScalePartVerts(ChocoboModelPart* part, s16 scale, s32 force) {
    MATRIX* m;
    s16* out;
    SVECTOR* verts;
    u32 i;
    u32 n;

    m = (MATRIX*)getScratchAddr(0);
    out = (s16*)(m + 1);
    if ((part->verts->flags & 1) && !force) {
        return;
    }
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
    verts = part->verts->verts;
    n = part->nVerts;
    for (i = 0; i < n; i++) {
        gte_ldv0(&verts[i]);
        gte_rt();
        gte_stlvnl(out);
        verts[i].vx = out[0];
        verts[i].vy = out[2];
        verts[i].vz = out[4];
    }
    part->verts->flags |= 1;
}

void func_800AFDBC(ChocoboModelAnim* anim, s16 scale, s32 force) {
    MATRIX* m;
    SVECTOR* in;
    s16* out;
    s16* values;
    s16* extra;
    u32 i;
    u32 j;
    u32 n;
    u32 nValues;
    u32 nTriples;

    m = (MATRIX*)getScratchAddr(0);
    in = (SVECTOR*)getScratchAddr(0);
    out = (s16*)getScratchAddr(2);
    if (*(s32*)anim->data && !force) {
        return;
    }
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
    n = anim->nFrames;
    nValues = anim->nValues;
    for (j = 0; j < n; j++) {
        nTriples = nValues / 3;
        values = (s16*)(anim->framesOffset + (u_long)anim->data) + j * nValues;
        for (i = 0; i < nTriples; i++) {
            in->vx = values[i * 3];
            in->vy = values[i * 3 + 1];
            in->vz = values[i * 3 + 2];
            gte_ldv0(in);
            gte_rt();
            gte_stlvnl(out);
            values[i * 3] = out[0];
            values[i * 3 + 1] = out[2];
            values[i * 3 + 2] = out[4];
        }
        for (i = nTriples * 3; i < nValues; i++) {
            in->vx = values[i];
            gte_ldv0(in);
            gte_rt();
            gte_stlvnl(out);
            values[i] = out[0];
        }
    }
    n = anim->nExtra;
    nTriples = n / 3;
    for (j = 0; j < nTriples; j++) {
        extra = (s16*)(anim->extraOffset + (u_long)anim->data);
        extra += j * 3;
        in->vx = extra[0];
        in->vy = extra[1];
        in->vz = extra[2];
        gte_ldv0(in);
        gte_rt();
        gte_stlvnl(out);
        extra[0] = out[0];
        extra[1] = out[2];
        extra[2] = out[4];
    }
    for (j = nTriples * 3; j < n; j++) {
        extra = (s16*)(anim->extraOffset + (u_long)anim->data);
        extra += j;
        in->vx = extra[0];
        gte_ldv0(in);
        gte_rt();
        gte_stlvnl(out);
        extra[0] = out[0];
    }
    *(s32*)anim->data = 1;
}

s32 ChocoboModelApplyPartRotation(ChocoboModel* model, u8* data) {
    ChocoboModelPart* parts;
    u32 i;
    u32 n;
    s16 x;
    s16 y;
    s16 z;
    SVECTOR unused;

    n = model->nParts;
    parts = (ChocoboModelPart*)(model->partsOffset + (u_long)model->data);
    x = (data[1] << 8) | data[0];
    y = (data[3] << 8) | data[2];
    z = (data[5] << 8) | data[4];
    *(u_long*)getScratchAddr(0x80) = data[6];
    for (i = 0; i < n; i++) {
        func_800B01B0(&parts[i], x, y, z);
    }
    return 1;
}

#define LIGHT_VERTEX(r, g, b, col)                                                                                     \
    gte_LoadMAC(r, g, b);                                                                                              \
    gte_ldcv(col);                                                                                                     \
    gte_gpl0()

#ifdef PLATFORM_PSYZ
// Native tags hold the full link, not a 24-bit address.
#define MODEL_PRIM_LINKED(prim) (getaddr(prim) != 0)
#else
#define MODEL_PRIM_LINKED(prim) (*(u32*)(prim) << 8)
#endif

void func_800B01B0(ChocoboModelPart* part, s16 r, s16 g, s16 b) {
    u8* pkt;
    u8* poly;
    u32 counts;
    u32 n;
    u32 i;
    u8 code;
    s32 cr;
    s32 cg;
    s32 cb;

    pkt = part->prims;
    poly = (u8*)part->verts + part->polygonsOffset;
    if (D_800B66CC.index) {
        pkt += CHOCOBO_PART_PRIMS_SIZE(*part);
    }
    gte_lddp(0x10);
    cr = r << 4;
    cg = g << 4;
    cb = b << 4;
    if (*(s32*)0x1F800200 & 1) {
        counts = *(u32*)&part->nGT4;
        n = counts & 0xFF;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_GT4), poly += 0x18) {
            code = ((POLY_GT4*)pkt)->code;
            LIGHT_VERTEX(cr, cg, cb, poly + 4);
            LIGHT_VERTEX(cr, cg, cb, poly + 8);
            LIGHT_VERTEX(cr, cg, cb, poly + 12);
            gte_strgb_0(&((POLY_GT4*)pkt)->r0);
            gte_strgb_1(&((POLY_GT4*)pkt)->r1);
            gte_strgb(&((POLY_GT4*)pkt)->r2);
            LIGHT_VERTEX(cr, cg, cb, poly + 16);
            gte_strgb(&((POLY_GT4*)pkt)->r3);
            ((POLY_GT4*)pkt)->code = code;
        }
        n = (counts & 0xFF00) >> 8;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_GT3), poly += 0x14) {
            code = ((POLY_GT3*)pkt)->code;
            LIGHT_VERTEX(cr, cg, cb, poly + 4);
            LIGHT_VERTEX(cr, cg, cb, poly + 8);
            LIGHT_VERTEX(cr, cg, cb, poly + 12);
            gte_strgb_0(&((POLY_GT3*)pkt)->r0);
            gte_strgb_1(&((POLY_GT3*)pkt)->r1);
            gte_strgb(&((POLY_GT3*)pkt)->r2);
            ((POLY_GT3*)pkt)->code = code;
        }
        n = (counts >> 16) & 0xFF;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_FT4), poly += 0xC) {
            code = ((POLY_FT4*)pkt)->code;
            LIGHT_VERTEX(cr, cg, cb, poly + 4);
            gte_strgb(&((POLY_FT4*)pkt)->r0);
            ((POLY_FT4*)pkt)->code = code;
        }
        n = counts >> 24;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_FT3), poly += 0xC) {
            code = ((POLY_FT3*)pkt)->code;
            LIGHT_VERTEX(cr, cg, cb, poly + 4);
            gte_strgb(&((POLY_FT3*)pkt)->r0);
            ((POLY_FT3*)pkt)->code = code;
        }
        counts = *(u32*)&part->nF3;
        n = counts & 0xFF;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_F3), poly += 0x8) {
            code = ((POLY_F3*)pkt)->code;
            LIGHT_VERTEX(cr, cg, cb, poly + 4);
            gte_strgb(&((POLY_F3*)pkt)->r0);
            ((POLY_F3*)pkt)->code = code;
        }
        n = (counts & 0xFF00) >> 8;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_F4), poly += 0x8) {
            code = ((POLY_F4*)pkt)->code;
            LIGHT_VERTEX(cr, cg, cb, poly + 4);
            gte_strgb(&((POLY_F4*)pkt)->r0);
            ((POLY_F4*)pkt)->code = code;
        }
        n = (counts >> 16) & 0xFF;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_G3), poly += 0x10) {
            code = ((POLY_G3*)pkt)->code;
            LIGHT_VERTEX(cr, cg, cb, poly + 4);
            LIGHT_VERTEX(cr, cg, cb, poly + 8);
            LIGHT_VERTEX(cr, cg, cb, poly + 12);
            gte_strgb_0(&((POLY_G3*)pkt)->r0);
            gte_strgb_1(&((POLY_G3*)pkt)->r1);
            gte_strgb(&((POLY_G3*)pkt)->r2);
            ((POLY_G3*)pkt)->code = code;
        }
        n = counts >> 24;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_G4), poly += 0x14) {
            code = ((POLY_G4*)pkt)->code;
            LIGHT_VERTEX(cr, cg, cb, poly + 4);
            LIGHT_VERTEX(cr, cg, cb, poly + 8);
            LIGHT_VERTEX(cr, cg, cb, poly + 12);
            gte_strgb_0(&((POLY_G4*)pkt)->r0);
            gte_strgb_1(&((POLY_G4*)pkt)->r1);
            gte_strgb(&((POLY_G4*)pkt)->r2);
            LIGHT_VERTEX(cr, cg, cb, poly + 16);
            gte_strgb(&((POLY_G4*)pkt)->r3);
            ((POLY_G4*)pkt)->code = code;
        }
    } else {
        // Only relight packets that are linked into an ordering table.
        counts = *(u32*)&part->nGT4;
        n = counts & 0xFF;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_GT4), poly += 0x18) {
            if (MODEL_PRIM_LINKED(pkt)) {
                code = ((POLY_GT4*)pkt)->code;
                LIGHT_VERTEX(cr, cg, cb, poly + 4);
                LIGHT_VERTEX(cr, cg, cb, poly + 8);
                LIGHT_VERTEX(cr, cg, cb, poly + 12);
                gte_strgb_0(&((POLY_GT4*)pkt)->r0);
                gte_strgb_1(&((POLY_GT4*)pkt)->r1);
                gte_strgb(&((POLY_GT4*)pkt)->r2);
                LIGHT_VERTEX(cr, cg, cb, poly + 16);
                gte_strgb(&((POLY_GT4*)pkt)->r3);
                ((POLY_GT4*)pkt)->code = code;
            }
        }
        n = (counts & 0xFF00) >> 8;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_GT3), poly += 0x14) {
            if (MODEL_PRIM_LINKED(pkt)) {
                code = ((POLY_GT3*)pkt)->code;
                LIGHT_VERTEX(cr, cg, cb, poly + 4);
                LIGHT_VERTEX(cr, cg, cb, poly + 8);
                LIGHT_VERTEX(cr, cg, cb, poly + 12);
                gte_strgb_0(&((POLY_GT3*)pkt)->r0);
                gte_strgb_1(&((POLY_GT3*)pkt)->r1);
                gte_strgb(&((POLY_GT3*)pkt)->r2);
                ((POLY_GT3*)pkt)->code = code;
            }
        }
        n = (counts >> 16) & 0xFF;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_FT4), poly += 0xC) {
            if (MODEL_PRIM_LINKED(pkt)) {
                code = ((POLY_FT4*)pkt)->code;
                LIGHT_VERTEX(cr, cg, cb, poly + 4);
                gte_strgb(&((POLY_FT4*)pkt)->r0);
                ((POLY_FT4*)pkt)->code = code;
            }
        }
        n = counts >> 24;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_FT3), poly += 0xC) {
            if (MODEL_PRIM_LINKED(pkt)) {
                code = ((POLY_FT3*)pkt)->code;
                LIGHT_VERTEX(cr, cg, cb, poly + 4);
                gte_strgb(&((POLY_FT3*)pkt)->r0);
                ((POLY_FT3*)pkt)->code = code;
            }
        }
        counts = *(u32*)&part->nF3;
        n = counts & 0xFF;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_F3), poly += 0x8) {
            if (MODEL_PRIM_LINKED(pkt)) {
                code = ((POLY_F3*)pkt)->code;
                LIGHT_VERTEX(cr, cg, cb, poly + 4);
                gte_strgb(&((POLY_F3*)pkt)->r0);
                ((POLY_F3*)pkt)->code = code;
            }
        }
        n = (counts & 0xFF00) >> 8;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_F4), poly += 0x8) {
            if (MODEL_PRIM_LINKED(pkt)) {
                code = ((POLY_F4*)pkt)->code;
                LIGHT_VERTEX(cr, cg, cb, poly + 4);
                gte_strgb(&((POLY_F4*)pkt)->r0);
                ((POLY_F4*)pkt)->code = code;
            }
        }
        n = (counts >> 16) & 0xFF;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_G3), poly += 0x10) {
            if (MODEL_PRIM_LINKED(pkt)) {
                code = ((POLY_G3*)pkt)->code;
                LIGHT_VERTEX(cr, cg, cb, poly + 4);
                LIGHT_VERTEX(cr, cg, cb, poly + 8);
                LIGHT_VERTEX(cr, cg, cb, poly + 12);
                gte_strgb_0(&((POLY_G3*)pkt)->r0);
                gte_strgb_1(&((POLY_G3*)pkt)->r1);
                gte_strgb(&((POLY_G3*)pkt)->r2);
                ((POLY_G3*)pkt)->code = code;
            }
        }
        n = counts >> 24;
        for (i = 0; i < n; i++, pkt += sizeof(POLY_G4), poly += 0x14) {
            if (MODEL_PRIM_LINKED(pkt)) {
                code = ((POLY_G4*)pkt)->code;
                LIGHT_VERTEX(cr, cg, cb, poly + 4);
                LIGHT_VERTEX(cr, cg, cb, poly + 8);
                LIGHT_VERTEX(cr, cg, cb, poly + 12);
                gte_strgb_0(&((POLY_G4*)pkt)->r0);
                gte_strgb_1(&((POLY_G4*)pkt)->r1);
                gte_strgb(&((POLY_G4*)pkt)->r2);
                LIGHT_VERTEX(cr, cg, cb, poly + 16);
                gte_strgb(&((POLY_G4*)pkt)->r3);
                ((POLY_G4*)pkt)->code = code;
            }
        }
    }
}

s32 func_800B0E7C(ChocoboModel* model, u8* data) {
    ChocoboModelPart* parts;
    u8* prim;
    u32 i;
    u32 j;
    u32 k;
    u32 n;
    u32 on;

    parts = (ChocoboModelPart*)(model->partsOffset + (u_long)model->data);
    on = data[0];
    for (i = 0; i < model->nParts; i++) {
        for (j = 0; j < 2; j++) {
            prim = parts[i].prims;
            if (j) {
                prim += CHOCOBO_PART_PRIMS_SIZE(parts[i]);
            }
            n = parts[i].nGT4;
            for (k = 0; k < n; k++) {
                setSemiTrans((POLY_GT4*)prim, on);
                setShadeTex((POLY_GT4*)prim, on);
                prim += sizeof(POLY_GT4);
            }
            n = parts[i].nGT3;
            for (k = 0; k < n; k++) {
                setSemiTrans((POLY_GT3*)prim, on);
                setShadeTex((POLY_GT3*)prim, on);
                prim += sizeof(POLY_GT3);
            }
            n = parts[i].nFT4;
            for (k = 0; k < n; k++) {
                setSemiTrans((POLY_FT4*)prim, on);
                setShadeTex((POLY_FT4*)prim, on);
                prim += sizeof(POLY_FT4);
            }
            n = parts[i].nFT3;
            for (k = 0; k < n; k++) {
                setSemiTrans((POLY_FT3*)prim, on);
                setShadeTex((POLY_FT3*)prim, on);
                prim += sizeof(POLY_FT3);
            }
            n = parts[i].nF3;
            for (k = 0; k < n; k++) {
                setSemiTrans((POLY_F3*)prim, on);
                setShadeTex((POLY_F3*)prim, on);
                prim += sizeof(POLY_F3);
            }
            n = parts[i].nF4;
            for (k = 0; k < n; k++) {
                setSemiTrans((POLY_F4*)prim, on);
                setShadeTex((POLY_F4*)prim, on);
                prim += sizeof(POLY_F4);
            }
            n = parts[i].nG3;
            for (k = 0; k < n; k++) {
                setSemiTrans((POLY_G3*)prim, on);
                setShadeTex((POLY_G3*)prim, on);
                prim += sizeof(POLY_G3);
            }
            n = parts[i].nG4;
            for (k = 0; k < n; k++) {
                setSemiTrans((POLY_G4*)prim, on);
                setShadeTex((POLY_G4*)prim, on);
                prim += sizeof(POLY_G4);
            }
        }
    }
    return 1;
}
