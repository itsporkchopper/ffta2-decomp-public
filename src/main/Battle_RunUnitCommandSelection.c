#include "types.h"
typedef struct { u8 pad[0xc]; void (*yield)(s32); } TaskYieldAccess;
typedef struct { u32 f0; u8 pad[0xc]; u32 choiceTypeIndex : 6; } UnitCommandChoiceContextView;
typedef struct { u32 selectionCode; u8 pad[8]; u32 selectionArgument; } UnitCommandSelectionResultView;
extern void BattleMenu_CreateChoiceHost(void *configuration);
extern void BattleMenu_CopyChoiceResult(void *resultOut);
extern void BattleMenu_CopyChoiceConfiguration(void *configurationOut);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 unit, s32 requestUnitSelection);
u32 Battle_RunUnitCommandSelection(UnitCommandChoiceContextView *choiceConfiguration, UnitCommandSelectionResultView *selectionOut, TaskYieldAccess *waitContext)
{
    BOOL unitWindowFollowsSelection = choiceConfiguration->choiceTypeIndex == 0xb;
    BattleMenu_CreateChoiceHost(choiceConfiguration);
    waitContext->yield(1);
    for (;;) {
        BattleMenu_CopyChoiceResult(selectionOut);
        BattleMenu_CopyChoiceConfiguration(choiceConfiguration);
        if (selectionOut->selectionCode != 0) return selectionOut->selectionCode;
        if (unitWindowFollowsSelection) Battle_SetUnitWindowSelectionFromUnit(selectionOut->selectionArgument, 0);
        waitContext->yield(1);
    }
}
