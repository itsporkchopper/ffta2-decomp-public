#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { s16 baseDepth; u16 largerDepthBias : 1; u16 emitted : 1; } MapTileMergeCell;
typedef struct {
    s16 x, y, textureU, textureV; u16 vertexColor;
    u8 fa, bandCount;
    u32 flipTextureU : 1;
    MapTileMergeCell cells[4][2];
} MapTileMergeBlock;
typedef struct { s16 x, y, z, u, v, pad; } MapTileMergeVertex;
typedef struct { u16 largerDepthBias : 1; u16 emitted : 1; } MapTileMergeCellFlags;
#define FWAT(b, c) ((MapTileMergeCellFlags *)((u8 *)(b) + (c) * 8))

extern void MI_CpuCopy8(void *, void *, u32);

#define COPYMOD(DH, DX, OP) \
    MI_CpuCopy8(&quadVertices[0], &quadVertices[1], 12); \
    quadVertices[1].y += (DH); \
    quadVertices[1].v += (DH); \
    MI_CpuCopy8(&quadVertices[1], &quadVertices[2], 12); \
    quadVertices[2].x += (DX); \
    quadVertices[2].u OP (DX); \
    MI_CpuCopy8(&quadVertices[0], &quadVertices[3], 12); \
    quadVertices[3].x += (DX); \
    quadVertices[3].u OP (DX)

static inline void initq(MapTileMergeVertex *vertexOut, s16 x, s16 y, s16 z, s16 textureU, s16 textureV)
{
    vertexOut->x = x;
    vertexOut->y = y;
    vertexOut->z = z;
    vertexOut->u = textureU;
    vertexOut->v = textureV;
}

static inline s32 initqw(MapTileMergeVertex *vertexOut, MapTileMergeBlock *mergeBlock, s16 x, s16 y, s16 z, s16 textureUBase, s16 textureV)
{
    s32 mirroredTextureU;
    s32 mergedHeightShifted16;
    mirroredTextureU = textureUBase + 0x1e;
    mergedHeightShifted16 = mergeBlock->bandCount << 19;
    vertexOut->z = z;
    vertexOut->x = x;
    vertexOut->y = y;
    vertexOut->u = mirroredTextureU;
    *(u16 *)&vertexOut->u = (u16)mirroredTextureU;
    vertexOut->v = textureV;
    return mergedHeightShifted16;
}

#define REG(a) (*(vu32 *)(a))
static inline void G3_Color(u32 vertexColor) { REG(0x4000480) = vertexColor; }
static inline void G3_Begin(u32 primitiveType) { REG(0x4000500) = primitiveType; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
static inline void G3_TexCoord(s32 textureSFx12, s32 textureTFx12) { REG(0x4000488) = (u32)(u16)(s16)(textureSFx12 >> 8) | ((u32)(u16)(s16)(textureTFx12 >> 8) << 16); }
static inline void G3_Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }

void Map_EmitMergedTileQuads(s32 unused, MapTileMergeBlock *mergeBlockIn, s32 unused2)
{
    s32 dummy_;
    MapTileMergeVertex quadVertices[4];
    u8 totalCellCount;
    s32 mergePass;
    u8 bandIndex;
    s32 useLargerDepthBias;
    MapTileMergeBlock *mergeBlock;
    s16 baseDepth;
    s32 mergedHeightShifted16;
    MapTileMergeCellFlags *halfFlagsBase, *cellFlags, *rightHalfFlags;
    s32 matchingCellCount;
    s32 emitQuad;
    s16 textureUBaseScratch;
    s32 bandYOffset;
    u8 coveredCellCount;
    u8 halfIndex;

    mergeBlock = mergeBlockIn;
    coveredCellCount = 0;
    mergePass = 0;
    totalCellCount = (u8)(mergeBlock->bandCount * 2);
    do {
        emitQuad = matchingCellCount = 0;
        switch (mergePass) {
        case 0:
            baseDepth = mergeBlock->cells[0][0].baseDepth;
            useLargerDepthBias = mergeBlock->cells[0][0].largerDepthBias;
            halfIndex = 0;
            goto s0_rc;
        s0_rb:
            bandIndex = 0;
            goto s0_cc;
        s0_cb:
            if (baseDepth != mergeBlock->cells[bandIndex][halfIndex].baseDepth || useLargerDepthBias != mergeBlock->cells[bandIndex][halfIndex].largerDepthBias) goto s0_rn;
            matchingCellCount = (u8)(matchingCellCount + 1);
            bandIndex = (u8)(bandIndex + 1);
        s0_cc:
            if (bandIndex < mergeBlock->bandCount) goto s0_cb;
        s0_rn:
            halfIndex = (u8)(halfIndex + 1);
        s0_rc:
            if (halfIndex < 2) goto s0_rb;
            if (matchingCellCount == totalCellCount) {
            if (mergeBlock->flipTextureU) {
                mergedHeightShifted16 = initqw(&quadVertices[0], mergeBlock, mergeBlock->x, mergeBlock->y, baseDepth, ((volatile MapTileMergeBlock *)mergeBlock)->textureU, mergeBlock->textureV);
                COPYMOD(mergedHeightShifted16 >> 16, 0x20, -=);
            } else {
                mergedHeightShifted16 = mergeBlock->bandCount << 19;
                initq(&quadVertices[0], mergeBlock->x, mergeBlock->y, baseDepth, mergeBlock->textureU, mergeBlock->textureV);
                COPYMOD(mergedHeightShifted16 >> 16, 0x20, +=);
            }
            coveredCellCount = totalCellCount;
            emitQuad = 1;
            }
            mergePass = 1;
            break;
        case 1:
            baseDepth = mergeBlock->cells[0][0].baseDepth;
            useLargerDepthBias = mergeBlock->cells[0][0].largerDepthBias;
            bandIndex = 0;
            goto s1_cc;
        s1_cb:
            cellFlags = FWAT((MapTileMergeCellFlags *)((u8 *)mergeBlock + 0x12), bandIndex);
            if (cellFlags->emitted == 0 && mergeBlock->cells[bandIndex][0].baseDepth == baseDepth && cellFlags->largerDepthBias == useLargerDepthBias) matchingCellCount = (u8)(matchingCellCount + 1);
            bandIndex = (u8)(bandIndex + 1);
        s1_cc:
            if (bandIndex < mergeBlock->bandCount) goto s1_cb;
            if (matchingCellCount == mergeBlock->bandCount) {
            if (mergeBlock->flipTextureU) {
                textureUBaseScratch = mergeBlock->textureU + 0x10;
                mergedHeightShifted16 = mergeBlock->bandCount << 19;
                initq(&quadVertices[0], mergeBlock->x, mergeBlock->y, baseDepth, textureUBaseScratch + 0xe, mergeBlock->textureV);
                COPYMOD(mergedHeightShifted16 >> 16, 0x10, -=);
            } else {
                mergedHeightShifted16 = mergeBlock->bandCount << 19;
                initq(&quadVertices[0], mergeBlock->x, mergeBlock->y, baseDepth, mergeBlock->textureU, mergeBlock->textureV);
                COPYMOD(mergedHeightShifted16 >> 16, 0x10, +=);
            }
            emitQuad = 1;
            bandIndex = 0;
            goto s1_fc;
        s1_fb:
            *(u16 *)FWAT(halfFlagsBase, bandIndex) |= 2;
            bandIndex = (u8)(bandIndex + 1);
        s1_fc:
            halfFlagsBase = (MapTileMergeCellFlags *)((u8 *)mergeBlock + 0x12);
            if (bandIndex < mergeBlock->bandCount) goto s1_fb;
            coveredCellCount = (u8)(coveredCellCount + mergeBlock->bandCount);
            }
            mergePass = 2;
            break;
        case 2:
            baseDepth = mergeBlock->cells[0][1].baseDepth;
            useLargerDepthBias = mergeBlock->cells[0][1].largerDepthBias;
            bandIndex = 0;
            goto s2_cc;
        s2_cb:
            cellFlags = FWAT((MapTileMergeCellFlags *)((u8 *)mergeBlock + 0x16), bandIndex);
            if (cellFlags->emitted == 0 && mergeBlock->cells[bandIndex][1].baseDepth == baseDepth && cellFlags->largerDepthBias == useLargerDepthBias) matchingCellCount = (u8)(matchingCellCount + 1);
            bandIndex = (u8)(bandIndex + 1);
        s2_cc:
            if (bandIndex < mergeBlock->bandCount) goto s2_cb;
            if (matchingCellCount == mergeBlock->bandCount) {
                if (mergeBlock->flipTextureU) {
                    mergedHeightShifted16 = mergeBlock->bandCount << 19;
                    initq(&quadVertices[0], mergeBlock->x + 0x10, mergeBlock->y, baseDepth, (textureUBaseScratch = mergeBlock->textureU) + 0xe, mergeBlock->textureV);
                    COPYMOD(mergedHeightShifted16 >> 16, 0x10, -=);
                } else {
                    mergedHeightShifted16 = mergeBlock->bandCount << 19;
                    initq(&quadVertices[0], mergeBlock->x + 0x10, mergeBlock->y, baseDepth, mergeBlock->textureU + 0x10, mergeBlock->textureV);
                    COPYMOD(mergedHeightShifted16 >> 16, 0x10, +=);
                }
                emitQuad = 1;
                bandIndex = 0;
                goto s2_fc;
            s2_fb:
                *(u16 *)FWAT(halfFlagsBase, bandIndex) |= 2;
                bandIndex = (u8)(bandIndex + 1);
            s2_fc:
                halfFlagsBase = (MapTileMergeCellFlags *)((u8 *)mergeBlock + 0x16);
                if (bandIndex < mergeBlock->bandCount) goto s2_fb;
                coveredCellCount = (u8)(coveredCellCount + mergeBlock->bandCount);
            }
            bandIndex = 0;
            mergePass = 3;
            break;
        case 3:
            bandYOffset = bandIndex << 3;
            cellFlags = FWAT((MapTileMergeCellFlags *)((u8 *)mergeBlock + 0x12), bandIndex);
            if (cellFlags->emitted != 0) goto s3_n;
            rightHalfFlags = FWAT((MapTileMergeCellFlags *)((u8 *)mergeBlock + 0x16), bandIndex);
            if (rightHalfFlags->emitted != 0) goto s3_n;
            baseDepth = mergeBlock->cells[bandIndex][0].baseDepth;
            if (baseDepth != mergeBlock->cells[bandIndex][1].baseDepth) goto s3_n;
            if (cellFlags->largerDepthBias != rightHalfFlags->largerDepthBias) goto s3_n;
            useLargerDepthBias = cellFlags->largerDepthBias;
            if (mergeBlock->flipTextureU) {
                initq(&quadVertices[0], mergeBlock->x, mergeBlock->y + bandYOffset, baseDepth, (textureUBaseScratch = mergeBlock->textureU) + 0x1e, mergeBlock->textureV + bandYOffset);
                COPYMOD(8, 0x20, -=);
            } else {
                initq(&quadVertices[0], mergeBlock->x, mergeBlock->y + bandYOffset, baseDepth, mergeBlock->textureU, mergeBlock->textureV + bandYOffset);
                COPYMOD(8, 0x20, +=);
            }
            *(u16 *)cellFlags |= 2;
            coveredCellCount = (u8)(coveredCellCount + 2);
            *(u16 *)rightHalfFlags |= 2;
            emitQuad = 1;
        s3_n:
            bandIndex = (u8)(bandIndex + 1);
            if (bandIndex == mergeBlock->bandCount) {
                bandIndex = 0;
                mergePass = 4;
            }
            break;
        case 4:
            bandYOffset = bandIndex << 3;
            cellFlags = FWAT((MapTileMergeCellFlags *)((u8 *)mergeBlock + 0x12), bandIndex);
            if (cellFlags->emitted != 0) goto s4_n;
            baseDepth = mergeBlock->cells[bandIndex][0].baseDepth;
            useLargerDepthBias = cellFlags->largerDepthBias;
            if (mergeBlock->flipTextureU) {
                initq(&quadVertices[0], mergeBlock->x, mergeBlock->y + bandYOffset, baseDepth, (textureUBaseScratch = mergeBlock->textureU + 0x10) + 0xe, mergeBlock->textureV + bandYOffset);
                COPYMOD(8, 0x10, -=);
            } else {
                initq(&quadVertices[0], mergeBlock->x, mergeBlock->y + bandYOffset, baseDepth, mergeBlock->textureU, mergeBlock->textureV + bandYOffset);
                COPYMOD(8, 0x10, +=);
            }
            *(u16 *)cellFlags |= 2;
            coveredCellCount = (u8)(coveredCellCount + 1);
            emitQuad = 1;
        s4_n:
            bandIndex = (u8)(bandIndex + 1);
            if (bandIndex == mergeBlock->bandCount) {
                bandIndex = 0;
                mergePass = 5;
            }
            break;
        case 5:
            bandYOffset = bandIndex << 3;
            cellFlags = FWAT((MapTileMergeCellFlags *)((u8 *)mergeBlock + 0x16), bandIndex);
            if (cellFlags->emitted != 0) goto s5_n;
            baseDepth = mergeBlock->cells[bandIndex][1].baseDepth;
            useLargerDepthBias = cellFlags->largerDepthBias;
            if (mergeBlock->flipTextureU) {
                initq(&quadVertices[0], mergeBlock->x + 0x10, mergeBlock->y + bandYOffset, baseDepth, (textureUBaseScratch = mergeBlock->textureU) + 0xe, mergeBlock->textureV + bandYOffset);
                COPYMOD(8, 0x10, -=);
            } else {
                initq(&quadVertices[0], mergeBlock->x + 0x10, mergeBlock->y + bandYOffset, baseDepth, mergeBlock->textureU + 0x10, mergeBlock->textureV + bandYOffset);
                COPYMOD(8, 0x10, +=);
            }
            *(u16 *)cellFlags |= 2;
            coveredCellCount = (u8)(coveredCellCount + 1);
            emitQuad = 1;
        s5_n:
            bandIndex = (u8)(bandIndex + 1);
            break;
        }
        if (emitQuad != 0) {
            s16 biasedDepth;
            s32 vertexIndex;
            if (useLargerDepthBias != 0) biasedDepth = quadVertices[0].z + 0x68;
            else biasedDepth = quadVertices[0].z + 0x48;
            G3_Begin(1);
            G3_Color(mergeBlock->vertexColor);
            vertexIndex = 0;
            goto ec;
        eb:
            {
                s32 x = quadVertices[vertexIndex].x;
                s32 y = quadVertices[vertexIndex].y;
                s32 textureUValue = quadVertices[vertexIndex].u;
                s32 textureVValue = quadVertices[vertexIndex].v;
                G3_TexCoord(textureUValue * 0x1000, textureVValue * 0x1000);
                G3_Vtx(x, y, biasedDepth);
            }
            vertexIndex++;
        ec:
            if (vertexIndex < 4) goto eb;
            G3_End();
        }
    } while (coveredCellCount != totalCellCount);
}
