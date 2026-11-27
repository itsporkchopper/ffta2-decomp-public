#include "types.h"
typedef struct { u8 pad[0xc91c]; u32 f91c; } G;
extern G *Battle_GetContext(void);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern void Battle_CreateAndResolveUnitAbilityActionList(s32, s32, s32, s32);
extern void BattleCalc_Release(void *);
extern void BattleVisual_PresentActionListAndUnitMessages(void *, u32, s32, s32);
extern void *Unit_GetProperty(s32, s32);
extern void BattleSlot_UpdateDerivedProperties(void *);
extern void Battle_ReleaseActionList(u32);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeIn(void);
void Battle_ExecuteAndPresentUnitAbility(s32 a, s32 b, s32 c, s32 d)
{
    UnitActor_RequestStatusIconFadeOut();
    Battle_CreateAndResolveUnitAbilityActionList(a, b, c, d);
    BattleCalc_Release((u8 *)Battle_GetContext() + 0xc46c);
    {
        G *g1 = Battle_GetContext();
        G *g2 = Battle_GetContext();
        BattleVisual_PresentActionListAndUnitMessages(g1, g2->f91c, 0, 0);
    }
    BattleSlot_UpdateDerivedProperties(Unit_GetProperty(a, 1));
    Battle_ReleaseActionList(Battle_GetContext()->f91c);
    Battle_GetContext()->f91c = 0;
    UnitActor_RequestStatusIconSelectionRebuild();
    UnitActor_RequestStatusIconFadeIn();
}
