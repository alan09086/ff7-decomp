//! PSYQ=3.3 COMM=true

#include <game.h>
#include <libetc.h>
#include <psxsdk/inline_c.h>

// Equivalent body, not a match. The original is hand-written assembly: its frame is 0x3C bytes, which GCC
// never emits, and it holds each product column in registers across the next GTE command. It is the routine
// that src/field/field_model.c has as FieldModelPrepareRender.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/mini/highway/nonmatchings/highway_model_gte", func_800B12B0);
#else
void func_800B1550(FieldModelPart* part);

void func_800B12B0(FieldModelEntry* model) {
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
        func_800B1550(part);
    }
}
#endif

// Hand-written assembly. This is the field copy's equivalent body
// (FieldModelAddToRender), with this file's types and symbols.
// No C match: t8 steps before the clip test, and loop 2 keeps a dead sll from a deleted giv.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/mini/highway/nonmatchings/highway_model_gte", func_800B1550);
#else
extern OT_TYPE* g_HighwayKawaiOt;
extern u8 g_HighwayKawaiBufferIndex[4];

// Scratchpad entry: one projected vertex, as in FieldModelAddToRender.
typedef struct {
    u32 sxy;
    u32 sz;
} HighwayModelScreenVertex;

#define HIGHWAY_MODEL_SCREEN_VERTEX(indices, n) (&screen[((indices) >> ((n) * 8)) & 0xFF])

// Depth of a triangle: the GTE average, scaled by ZSF3.
static u32 HighwayModelDepth3(HighwayModelScreenVertex* a, HighwayModelScreenVertex* b, HighwayModelScreenVertex* c) {
    u32 otz;

    gte_ldsz3(a->sz, b->sz, c->sz);
    gte_avsz3();
    gte_stotz(&otz);
    return otz;
}

// Depth of a quad: a quarter of the average of the four depths.
static s32 HighwayModelDepth4(HighwayModelScreenVertex* a, HighwayModelScreenVertex* b, HighwayModelScreenVertex* c,
                              HighwayModelScreenVertex* d) {
    return (s32)(a->sz + b->sz + c->sz + d->sz) / 16;
}

void func_800B1550(FieldModelPart* part) {
    HighwayModelScreenVertex* screen = (HighwayModelScreenVertex*)getScratchAddr(2);
    HighwayModelScreenVertex* out = screen;
    HighwayModelScreenVertex* a;
    HighwayModelScreenVertex* b;
    HighwayModelScreenVertex* c;
    HighwayModelScreenVertex* d;
    OT_TYPE* ot = g_HighwayKawaiOt;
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
    if (g_HighwayKawaiBufferIndex[0]) {
        cursor += part->packetBufferSize;
    }
    count = part->polyGT4Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_GT4), polygon += 6) {
        polyGT4 = (POLY_GT4*)cursor;
        a = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyGT4->x0 = a->sxy;
        *(u32*)&polyGT4->x1 = b->sxy;
        *(u32*)&polyGT4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyGT4, 0);
            continue;
        }
        *(u32*)&polyGT4->x3 = d->sxy;
        addPrim(&ot[HighwayModelDepth4(a, b, c, d)], polyGT4);
    }
    count = part->polyGT3Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_GT3), polygon += 5) {
        polyGT3 = (POLY_GT3*)cursor;
        a = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyGT3->x0 = a->sxy;
        *(u32*)&polyGT3->x1 = b->sxy;
        *(u32*)&polyGT3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyGT3, 0);
            continue;
        }
        addPrim(&ot[HighwayModelDepth3(a, b, c)], polyGT3);
    }
    count = part->polyFT4Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_FT4), polygon += 3) {
        polyFT4 = (POLY_FT4*)cursor;
        a = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyFT4->x0 = a->sxy;
        *(u32*)&polyFT4->x1 = b->sxy;
        *(u32*)&polyFT4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyFT4, 0);
            continue;
        }
        *(u32*)&polyFT4->x3 = d->sxy;
        addPrim(&ot[HighwayModelDepth4(a, b, c, d)], polyFT4);
    }
    count = part->polyFT3Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_FT3), polygon += 3) {
        polyFT3 = (POLY_FT3*)cursor;
        a = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyFT3->x0 = a->sxy;
        *(u32*)&polyFT3->x1 = b->sxy;
        *(u32*)&polyFT3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyFT3, 0);
            continue;
        }
        addPrim(&ot[HighwayModelDepth3(a, b, c)], polyFT3);
    }
    count = part->polyF3Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_F3), polygon += 2) {
        polyF3 = (POLY_F3*)cursor;
        a = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyF3->x0 = a->sxy;
        *(u32*)&polyF3->x1 = b->sxy;
        *(u32*)&polyF3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyF3, 0);
            continue;
        }
        addPrim(&ot[HighwayModelDepth3(a, b, c)], polyF3);
    }
    count = part->polyF4Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_F4), polygon += 2) {
        polyF4 = (POLY_F4*)cursor;
        a = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyF4->x0 = a->sxy;
        *(u32*)&polyF4->x1 = b->sxy;
        *(u32*)&polyF4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyF4, 0);
            continue;
        }
        *(u32*)&polyF4->x3 = d->sxy;
        addPrim(&ot[HighwayModelDepth4(a, b, c, d)], polyF4);
    }
    count = part->polyG3Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_G3), polygon += 4) {
        polyG3 = (POLY_G3*)cursor;
        a = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 2);
        *(u32*)&polyG3->x0 = a->sxy;
        *(u32*)&polyG3->x1 = b->sxy;
        *(u32*)&polyG3->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyG3, 0);
            continue;
        }
        addPrim(&ot[HighwayModelDepth3(a, b, c)], polyG3);
    }
    count = part->polyG4Count;
    for (i = 0; i < count; i++, cursor += sizeof(POLY_G4), polygon += 5) {
        polyG4 = (POLY_G4*)cursor;
        a = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 0);
        b = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 1);
        c = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 2);
        d = HIGHWAY_MODEL_SCREEN_VERTEX(polygon[0], 3);
        *(u32*)&polyG4->x0 = a->sxy;
        *(u32*)&polyG4->x1 = b->sxy;
        *(u32*)&polyG4->x2 = c->sxy;
        if (NormalClip(a->sxy, b->sxy, c->sxy) <= 0) {
            setaddr(polyG4, 0);
            continue;
        }
        *(u32*)&polyG4->x3 = d->sxy;
        addPrim(&ot[HighwayModelDepth4(a, b, c, d)], polyG4);
    }
}
#undef HIGHWAY_MODEL_SCREEN_VERTEX
#endif

// Equivalent body, not a match. The original is hand-written assembly: it builds each rotation with gpf and
// gpl on raw GTE registers and stores the columns between the commands, and it has a `sub`, an instruction GCC
// never emits. It is the routine that src/field/field_model.c has as FieldModelAnimCalcMtrxs; the body is the
// same, with this file's model type and sine table.
// Hand-written: a trapping `neg` at 800B2524, and `ori`/`sll 16` at
// 800B1FE8/800B1FEC builds 0x1F800022, which cc1 folds to `lui`/`ori`. No function compiled from C
// has either; the four copies of this routine have both.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/mini/highway/nonmatchings/highway_model_gte", func_800B1E98);
#else
extern s16 D_800B43C8[][2]; // sine, cosine by byte angle

// The animation flags and values of one bone in an animation.
typedef struct {
    u8 flags; // bits 0-2: rotation X, Y, Z is animated; bits 4-6: translation X, Y, Z is animated
    u8 rotation[3];
    u8 translation[3];
    u8 pad;
} HighwayBoneAnim;

// Scratchpad layout of func_800B1E98.
typedef struct {
    /* 0x00 */ u32 flags; // bit 0: add the animation's translations; bit 1: apply the model's own transform
    /* 0x04 */ u32 unk4[2];
    /* 0x0C */ s16* frameTranslations;
    /* 0x10 */ s16* staticTranslations;
    /* 0x14 */ u32 unk14[3];
    /* 0x20 */ MATRIX matrices[1]; // the root, then one per bone
} HighwayAnimScratch;

// The rotation for three byte angles. The model's own rotation and a bone's rotation use the same three column
// vectors in a different order, and the model's has one of them negated.
static void HighwayModelAnimRotation(MATRIX* local, u32 angleX, u32 angleY, u32 angleZ, s32 isModel) {
    s32 sinX = D_800B43C8[angleX][0];
    s32 cosX = D_800B43C8[angleX][1];
    s32 sinY = D_800B43C8[angleY][0];
    s32 cosY = D_800B43C8[angleY][1];
    s32 sinZ = D_800B43C8[angleZ][0];
    s32 cosZ = D_800B43C8[angleZ][1];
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
static void HighwayModelRotateColumns(MATRIX* local, MATRIX* out) {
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

void func_800B1E98(FieldModelEntry* model, MATRIX* matrix, s32 animationId, s32 frame) {
    HighwayAnimScratch* scratch = (HighwayAnimScratch*)getScratchAddr(0);
    MATRIX local;
    FieldModelAnimation* animation;
    FieldModelBone* bones;
    HighwayBoneAnim* boneAnim;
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
        HighwayModelAnimRotation(&local, (u8)model->rotationX, (u8)model->rotationY, (u8)model->rotationZ, 1);
        HighwayModelRotateColumns(&local, &scratch->matrices[0]);
    } else {
        scratch->matrices[0] = *matrix;
    }

    animation = (FieldModelAnimation*)(model->modelData + model->animationOffset) + animationId;
    scratch->frameTranslations = (s16*)(animation->data + animation->translationOffset) + frame;
    scratch->staticTranslations = (s16*)(animation->data + animation->staticTranslationsOffset);
    rotations = animation->data + animation->rotationOffset + frame;
    boneCount = model->boneCount;
    frameCount = (s16)animation->frameCount;
    boneAnim = (HighwayBoneAnim*)(animation->data + sizeof(u32));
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
        HighwayModelAnimRotation(&local, angles[0], angles[1], angles[2], 0);
        HighwayModelRotateColumns(&local, bone);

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
