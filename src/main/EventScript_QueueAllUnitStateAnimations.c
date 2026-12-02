#include "battle_slot.h"
#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_QueueStateAnimationByUnit();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
void EventScript_QueueAllUnitStateAnimations(u32 stateAnimationMode)
{
    BattleSlot *battleSlot;
    u32 unit;
    s32 i;
    battleSlot = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (!z6(unit)) UnitActor_QueueStateAnimationByUnit(&Battle_GetContext()->actorManager, unit, stateAnimationMode);
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}
