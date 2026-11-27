#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
typedef struct {
    s16 vertex0X, vertex0Y, baseVertexZ;
    u8 p6[0x2d];
    u8 paletteIndex;
    u8 alpha;
    u8 vertexZMode;
    u8 visibilityBitIndex;
    u8 translationZ;
    u16 useIndividualDrawing : 1;
    u16 f38r : 15;
    u16 vertexZ;
} MapSortableLayerQuadView;
typedef struct { u8 p0[8]; u16 quadCount; u8 p[2]; MapSortableLayerQuadView quads[1]; } MapSortableQuadSectionView;
typedef struct { u8 p0[8]; u8 animationCount; u8 p9[3]; u32 animationOffsets[1]; } MapAnimationSectionOffsetTableView;
typedef struct { u8 p0[6]; u16 recordCount; u8 recordStrideBytes; u8 p9[7]; u16 recordsOffset; } MapQuadAnimationDefinitionPrefixView;
typedef struct {
    u8 p0[0x16];
    u16 batchedQuadCount;
    u8 translationGroupCount;
    u8 p19;
    u16 batchedQuadsPerTranslationGroup[8];
    u16 individualQuadCount;
    u8 paletteGroupCount;
    u8 p2d;
    u16 individualQuadsPerPaletteGroup[8];
    u8 p3e[0x92];
    MapSortableQuadSectionView *quadSection;
    u8 pd4[0xc];
    u8 *animationSection;
} MapLayerQuadSortContextView;
extern void MI_CpuFill8(void *, s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void Mem_Free(void *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void Map_SortLayerQuadsAndRemapAnimations(MapLayerQuadSortContextView *map)
{
    u32 leftOriginalQuadIndex;
    u32 rightOriginalQuadIndex;
    u32 t;
    u16 *groupQuadCounts;
    MapSortableLayerQuadView *destinationQuad;
    u32 quadCount;
    MapSortableLayerQuadView *quadCopies;
    s32 scanIndex;
    u8 translationGroupKeys[8];
    u8 paletteGroupKeys[8];
    u16 *originalQuadIndices;
    u32 passIndex;
    MapQuadAnimationDefinitionPrefixView *animationDefinition;
    s32 groupCount;
    u16 *quadIndexCursor;
    s32 scratchByteCount;
    s32 quadCopyByteCount;
    quadCount = map->quadSection->quadCount;
    quadCopyByteCount = quadCount * 0x3c;
    scratchByteCount = quadCopyByteCount + quadCount * 2;
    quadCopies = Mem_AllocFromHeap(5, scratchByteCount >= 0 ? scratchByteCount : -scratchByteCount, 5, 0);
    MI_CpuFill8(quadCopies, 0, scratchByteCount);
    originalQuadIndices = (u16 *)((u8 *)quadCopies + quadCopyByteCount);
    MI_CpuCopy8(map->quadSection->quads, quadCopies, quadCopyByteCount);
    map->batchedQuadCount = 0;
    passIndex = 0;
    goto cA;
bA:
    if (quadCopies[passIndex].useIndividualDrawing == 0) {
        originalQuadIndices[map->batchedQuadCount] = passIndex;
        map->batchedQuadCount++;
    }
    passIndex++;
cA:
    if (passIndex < quadCount) goto bA;
    map->individualQuadCount = 0;
    if (map->batchedQuadCount < quadCount) {
        passIndex = 0;
        goto cB;
bB:
        if (quadCopies[passIndex].useIndividualDrawing != 0) {
            originalQuadIndices[map->batchedQuadCount + map->individualQuadCount] = passIndex;
            map->individualQuadCount++;
        }
        passIndex++;
cB:
        if (passIndex < quadCount) goto bB;
    }
    passIndex = map->batchedQuadCount - 1;
    goto cC;
oC:
    scanIndex = 0;
    goto cC2;
bC:
    t = scanIndex;
    scanIndex++;
    leftOriginalQuadIndex = originalQuadIndices[t];
    quadIndexCursor = &originalQuadIndices[t];
    rightOriginalQuadIndex = quadIndexCursor[1];
    { MapSortableLayerQuadView *leftBatchedQuad = &quadCopies[leftOriginalQuadIndex]; MapSortableLayerQuadView *rightBatchedQuad = &quadCopies[rightOriginalQuadIndex]; if (leftBatchedQuad->translationZ > rightBatchedQuad->translationZ) {
        quadIndexCursor[1] = leftOriginalQuadIndex;
        originalQuadIndices[t] = rightOriginalQuadIndex;
    } }
cC2:
    if ((s32)scanIndex < (s32)passIndex) goto bC;
    passIndex--;
cC:
    if ((s32)passIndex >= 0) goto oC;
    passIndex = 0;
    goto cD;
bD:
    destinationQuad = &map->quadSection->quads[passIndex];
    MI_CpuCopy8(&quadCopies[originalQuadIndices[passIndex]], destinationQuad, 0x3c);
    passIndex++;
cD:
    if ((s32)passIndex < map->batchedQuadCount) goto bD;
    passIndex = map->individualQuadCount - 1;
    goto cE;
oE:
    scanIndex = 0;
    goto cE2;
bE:
    t = scanIndex + map->batchedQuadCount;
    scanIndex++;
    leftOriginalQuadIndex = originalQuadIndices[t];
    quadIndexCursor = &originalQuadIndices[t];
    rightOriginalQuadIndex = quadIndexCursor[1];
    { MapSortableLayerQuadView *leftIndividualQuad = &quadCopies[leftOriginalQuadIndex]; MapSortableLayerQuadView *rightIndividualQuad = &quadCopies[rightOriginalQuadIndex]; if (leftIndividualQuad->paletteIndex > rightIndividualQuad->paletteIndex) {
        quadIndexCursor[1] = leftOriginalQuadIndex;
        originalQuadIndices[t] = rightOriginalQuadIndex;
    } }
cE2:
    if ((s32)scanIndex < (s32)passIndex) goto bE;
    passIndex--;
cE:
    if ((s32)passIndex >= 0) goto oE;
    passIndex = map->batchedQuadCount;
    goto cF;
bF:
    destinationQuad = &map->quadSection->quads[passIndex];
    MI_CpuCopy8(&quadCopies[originalQuadIndices[passIndex]], destinationQuad, 0x3c);
    passIndex++;
cF:
    if (passIndex < quadCount) goto bF;
    passIndex = 0;
    goto cG;
bG:
    scanIndex = 0;
    goto cG2;
bG2:
    if (translationGroupKeys[scanIndex] == ((u8 *)map->quadSection + passIndex * 0x3c)[0x43]) goto dG;
    scanIndex++;
cG2:
    groupCount = ((volatile MapLayerQuadSortContextView *)map)->translationGroupCount;
    if ((s32)scanIndex < groupCount) goto bG2;
dG:
    if (scanIndex == groupCount) {
        t = map->quadSection->quads[passIndex].translationZ;
        translationGroupKeys[scanIndex] = t;
        map->batchedQuadsPerTranslationGroup[scanIndex] = 1;
        map->translationGroupCount++;
    } else {
        groupQuadCounts = map->batchedQuadsPerTranslationGroup;
        groupQuadCounts[scanIndex] = groupQuadCounts[scanIndex] + 1;
    }
    passIndex++;
cG:
    if ((s32)passIndex < map->batchedQuadCount) goto bG;
    passIndex = map->batchedQuadCount;
    goto cH;
bH:
    scanIndex = 0;
    goto cH2;
bH2:
    if (paletteGroupKeys[scanIndex] == ((u8 *)map->quadSection + passIndex * 0x3c)[0x3f]) goto dH;
    scanIndex++;
cH2:
    groupCount = ((volatile MapLayerQuadSortContextView *)map)->paletteGroupCount;
    if ((s32)scanIndex < groupCount) goto bH2;
dH:
    if (scanIndex == groupCount) {
        t = map->quadSection->quads[passIndex].paletteIndex;
        paletteGroupKeys[scanIndex] = t;
        map->individualQuadsPerPaletteGroup[scanIndex] = 1;
        map->paletteGroupCount++;
    } else {
        groupQuadCounts = map->individualQuadsPerPaletteGroup;
        groupQuadCounts[scanIndex] = groupQuadCounts[scanIndex] + 1;
    }
    passIndex++;
cH:
    if (passIndex < quadCount) goto bH;
    if (map->animationSection != 0) {
        passIndex = 0;
        goto cI;
bI:
        animationDefinition = (MapQuadAnimationDefinitionPrefixView *)(map->animationSection + ((MapAnimationSectionOffsetTableView *)map->animationSection)->animationOffsets[passIndex]);
        quadIndexCursor = (u16 *)((u8 *)animationDefinition + animationDefinition->recordsOffset);
        scanIndex = 0;
        goto cI2;
bI2:
        t = 0;
        goto cI3;
bI3:
        if (*quadIndexCursor == originalQuadIndices[t]) {
            *quadIndexCursor = t;
            goto dI;
        }
        t++;
cI3:
        if (t < quadCount) goto bI3;
dI:
        quadIndexCursor = (u16 *)((u8 *)quadIndexCursor + animationDefinition->recordStrideBytes);
        scanIndex++;
cI2:
        if (scanIndex < animationDefinition->recordCount) goto bI2;
        passIndex++;
cI:
        if ((s32)passIndex < ((MapAnimationSectionOffsetTableView *)map->animationSection)->animationCount) goto bI;
    }
    if (quadCopies != 0) Mem_Free(quadCopies);
    {
        MapSortableLayerQuadView *quadCursor = map->quadSection->quads;
        passIndex = 0;
        goto cJ;
bJ:
        switch (quadCursor->vertexZMode) {
        case 0: quadCursor->vertexZ = quadCursor->baseVertexZ + 0x68; break;
        case 1: quadCursor->vertexZ = quadCursor->baseVertexZ + 0x48; break;
        case 2: quadCursor->vertexZ = 0x890; break;
        case 3: quadCursor->vertexZ = 0x20; break;
        }
        passIndex++;
        quadCursor++;
cJ:
        if (passIndex < quadCount) goto bJ;
    }
}
