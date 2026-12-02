#include "battle_action.h"
extern UnitAiTileIndexList *Battle_GetAiTargetTileIndexList(UnitAiRuntime *aiContext);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
typedef s32 (*RecordComparator)(void *left, void *right);
extern void Array_SortRecordsWithWorkspace(s32 *workspace, u8 *base, s32 recordSize, s32 recordCount, RecordComparator compare);
extern s32 Array_CompareGridIndicesByPrimaryInfluenceDescending(void *left, void *right);
extern s32 Array_CompareGridIndicesByPrimaryInfluenceAscending(void *left, void *right);
extern s32 Array_CompareGridIndicesBySecondaryInfluenceDescending(void *left, void *right);
extern s32 Array_CompareGridIndicesBySecondaryInfluenceAscending(void *left, void *right);
extern s32 Array_CompareGridIndicesByPrimaryInfluenceAscendingViaDifference(void *left, void *right);
extern s32 Array_CompareGridIndicesByPrimaryInfluenceDescendingViaDifference(void *left, void *right);
extern s32 Array_CompareGridIndicesByEvaluationDescending(void *left, void *right);
extern s32 Array_CompareGridIndicesByEvaluationAscending(void *left, void *right);
extern s32 Array_CompareGridIndicesByDistanceAscending(void *left, void *right);
extern s32 Array_CompareGridIndicesByDistanceDescending(void *left, void *right);
extern s32 Array_CompareGridIndicesByRandomKey(void *left, void *right);

const RecordComparator gArrayGridIndexSortComparators[] = {
    Array_CompareGridIndicesByPrimaryInfluenceDescending,
    Array_CompareGridIndicesByPrimaryInfluenceAscending,
    Array_CompareGridIndicesBySecondaryInfluenceDescending,
    Array_CompareGridIndicesBySecondaryInfluenceAscending,
    Array_CompareGridIndicesByPrimaryInfluenceAscendingViaDifference,
    Array_CompareGridIndicesByPrimaryInfluenceDescendingViaDifference,
    Array_CompareGridIndicesByEvaluationDescending,
    Array_CompareGridIndicesByEvaluationAscending,
    Array_CompareGridIndicesByDistanceAscending,
    Array_CompareGridIndicesByDistanceDescending,
    Array_CompareGridIndicesByRandomKey,
};
u32 Array_SortGridIndicesByMode(UnitAiRuntime *aiContext, u32 sortMode, u32 rebuildList)
{
    u32 tileCount = rebuildList;
    u8 sortWorkspace[0x64];
    UnitAiTileIndexList *tileIndexList = Battle_GetAiTargetTileIndexList(aiContext);
    u32 i;
    if (tileCount == 0) {
        tileCount = tileIndexList->tileCount;
    } else {
        tileCount = (u16)(aiContext->gridWidthTiles * aiContext->gridHeightTiles);
        MI_CpuFill8(tileIndexList->tileIndices, 0xff, 0x800);
        i = 0;
        goto c;
    b:
        tileIndexList->tileIndices[i] = i;
        i = (u16)(i + 1);
    c:
        if (i < tileCount) goto b;
        tileIndexList->tileCount = tileCount;
    }
    if (sortMode != 8 && sortMode != 9) goto sk;
    aiContext->distanceOriginTileX = aiContext->sourceTileX;
    aiContext->distanceOriginTileY = aiContext->sourceTileY;
sk:
    Array_SortRecordsWithWorkspace((s32 *)sortWorkspace, (u8 *)tileIndexList->tileIndices, 2, tileCount, gArrayGridIndexSortComparators[sortMode]);
    return tileCount;
}
