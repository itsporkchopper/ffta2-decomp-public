#include "battle_slot.h"

typedef struct UnitOrderRecord {
    u32 id;
    s16 readiness;
} UnitOrderRecord;

extern s32 Battle_GetUnitOrderReadinessIncrement(UnitOrderRecord *orderRecord);
extern u8 *Unit_GetProperty(u32 unit, s32 propertyId);

void Battle_AdvanceUnitOrderReadiness(UnitOrderRecord *orderRecord, s32 writeUnitReadiness)
{
    orderRecord->readiness = orderRecord->readiness + Battle_GetUnitOrderReadinessIncrement(orderRecord);
    if (writeUnitReadiness == 0) return;
    ((BattleSlot *)Unit_GetProperty(orderRecord->id, 1))->readiness = orderRecord->readiness;
}
