#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeSortOrReplaceUnitListArgumentFormat[];
extern void MI_CpuFill8(void *, s32, u32);
extern void BattleScript_GetUnitListMeanProjectedPosition(u32 *, s32, s32 *, s32 *);
extern void MATH_QSort(u32 *, s32, s32, void *, s32);
extern s32 BattleScript_CollectLivingNonEnemyUnits(u32 *, s32);
extern s32 BattleScript_CompareUnitsAroundCenter();
extern u16 gBattleScriptSortCenterX;
extern u16 gBattleScriptSortCenterY;
typedef struct BattleUnitListSortContext { u8 pad[0x114]; u16 unitCount; u8 pad2[0xe]; u32 *unitKeys; } BattleUnitListSortContext;
s32 BattleScriptNative_SortOrReplaceUnitList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    BattleUnitListSortContext *battleContext;
    u32 collectedUnits[12];
    s32 mode, meanX, meanY;
    battleContext = (BattleUnitListSortContext *)vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeSortOrReplaceUnitListArgumentFormat, &mode);
    MI_CpuFill8(collectedUnits, 0, 0x30);
    switch (mode) {
    case 0:
        BattleScript_GetUnitListMeanProjectedPosition(battleContext->unitKeys, battleContext->unitCount, &meanX, &meanY);
        gBattleScriptSortCenterX = meanX;
        gBattleScriptSortCenterY = meanY;
        MATH_QSort(battleContext->unitKeys, battleContext->unitCount, 4, BattleScript_CompareUnitsAroundCenter, 0);
        vmView->intResult = battleContext->unitCount;
        break;
    case 1: {
        s32 collectedCount = BattleScript_CollectLivingNonEnemyUnits(collectedUnits, 12);
        s32 unitIndex = 0;
        goto c;
    b:
        battleContext->unitKeys[unitIndex] = collectedUnits[unitIndex];
        unitIndex++;
    c:
        if (unitIndex < collectedCount) goto b;
        vmView->intResult = collectedCount;
        break;
    }
    }
    return 2;
}
