#include "menu_graphics_unit_strip_transition.h"
#include "types.h"
#include "unit_actor.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;
extern void MI_CpuFill8(void *, s32, s32);
extern void *UnitActor_GetUnit(UnitActor *);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_TestKoStatus(void *);
extern void Unit_ClearBattlePlacementState(void *);
extern void UnitActor_Release(UnitActorManager *, UnitActor *);
extern void Unit_SetFlag(void *, s32, s32);
extern void UnitActor_SetVisibleByUnit(void *, s32);
extern void UnitActor_SetAlphaByUnit(void *, s32);
extern s32 Unit_IsEligibleForCurrentOrderSelection(void *);
extern s32 MenuGraphics_IsUnitStripExitMarkedOrAbsent(void *);
extern s32 Unit_IsTypeRange9DToA2(void *);
extern void Unit_ResetTypeAndBaseProperties(void *);
extern void MenuGraphics_RefreshUnitResourceAndStatusIcons(void *);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_ClearUnitStripExitMarksForUnits(void *, s32);
extern s32 MenuGraphics_PollUnitResourceReadsComplete(void);
extern void UnitSelection_WaitUntilIdle(TaskYieldPrefixView *);
extern void Battle_BuildUnitOrder(void *, s32, s32, s32, void *, s32, s32);
extern void Unit_FinalizeBattleRemoval(void *);
extern void Unit_RemoveFromBattle(void *);
extern void MenuGraphics_ClearEligibleUnitStripExitMarks(void);
static inline BOOL m(void *unit, s32 propertyMask) { return (Unit_GetProperty(unit, 8) & propertyMask) != 0; }
void BattleVisual_ReconcileActorsAfterPresentation(UnitActorManager *actorManager, s32 flag, TaskYieldPrefixView *yieldContext)
{
    u32 affectedUnits[18];
    u8 unitKoStatus[0x12];
    u8 unitReleased[0x12];
    u8 unitRemoveFromBattle[0x12];
/*D0*/
    UnitActor *actor;
    UnitActor *next;
    void *unit;
    s32 i;
    s32 j;
/*D1*/
    MI_CpuFill8(unitKoStatus, 0, 0x12);
    MI_CpuFill8(unitReleased, 0, 0x12);
    MI_CpuFill8(unitRemoveFromBattle, 0, 0x12);
    actor = actorManager->activeActorHead;
    i = 0;
    goto cond;
loop:
    next = actor->next;
    unit = UnitActor_GetUnit(actor);
    if (m(unit, 0x20)) goto adv;
    if (Unit_TestKoStatus(unit) != 0 || (actor->unk_f4 & 1)) {
        Unit_ClearBattlePlacementState(unit);
        if (m(unit, 0x400) && flag == 0) goto c7c;
        if (actor->unk_f4 & 1) {
            if (!m(unit, 1)) unitRemoveFromBattle[i] = 1;
        }
        UnitActor_Release(actorManager, actor);
        unitKoStatus[i] = Unit_TestKoStatus(unit);
        unitReleased[i] = 1;
        affectedUnits[i] = (u32)unit;
        i++;
        Unit_SetFlag(unit, 1, 1);
        goto adv;
c7c:
        UnitActor_SetVisibleByUnit(unit, 1);
        UnitActor_SetAlphaByUnit(unit, 0x1f);
        goto adv;
    }
    if (Unit_IsEligibleForCurrentOrderSelection(unit) != 0) goto adv;
    if (MenuGraphics_IsUnitStripExitMarkedOrAbsent(unit) != 0) goto adv;
    unitReleased[i] = unitKoStatus[i] = 0;
    affectedUnits[i++] = (u32)unit;
adv:
    actor = next;
cond:
    if (actor != 0) goto loop;
    {
    j = flag = 0;
    goto jc1;
jb1:
    if (Unit_IsTypeRange9DToA2((void *)affectedUnits[j]) != 0) {
        Unit_ResetTypeAndBaseProperties((void *)affectedUnits[j]);
        MenuGraphics_RefreshUnitResourceAndStatusIcons((void *)affectedUnits[j]);
        flag = 1;
    }
    j++;
jc1:
    if (j < i) goto jb1;
    }
    if (flag != 0 && MenuGraphics_GetUnitStripState() != 0) {
        MenuGraphics_ClearUnitStripExitMarksForUnits(&actorManager->unk_25c8, 0x18);
        do {
            yieldContext->wait(1);
        } while (MenuGraphics_PollUnitResourceReadsComplete() == 0);
    }
    UnitSelection_WaitUntilIdle(yieldContext);
    Battle_BuildUnitOrder(&actorManager->unk_25c8, 0, 0x18, 0, affectedUnits, i, actorManager->unk_26ae);
    if (MenuGraphics_GetUnitStripState() != 0 && i != 0) {
        MenuGraphics_StartUnitStripUnitListTransition(affectedUnits, i & 0xff, 1);
        do {
            yieldContext->wait(1);
        } while (MenuGraphics_GetUnitStripState() != 1);
    }
    {
    j = 0;
    goto jc2;
jb2:
    if (unitReleased[j] != 0) {
        if (unitKoStatus[j] == 0) {
            Unit_SetFlag((void *)affectedUnits[j], 1, 0);
        }
        Unit_FinalizeBattleRemoval((void *)affectedUnits[j]);
    }
    if (unitRemoveFromBattle[j] != 0) {
        Unit_RemoveFromBattle((void *)affectedUnits[j]);
    }
    j++;
jc2:
    if (j < i) goto jb2;
    }
    MenuGraphics_ClearEligibleUnitStripExitMarks();
}
