#include "unit_data.h"
#include "battle_slot.h"

typedef struct {
    u8 pad[0xd];
    u8 aiProgramIndex;
    u8 pad1[0x3a - 0xe];
    u8 p0 : 4;
    u8 flag0x1fSet : 1;
    u8 flag0xdSet : 1;
    u8 flag0x2eSet : 1;
    u8 flag0xcSet : 1;
    u8 flag0x20Set : 1;
} EventUnitBattleStateTemplateView;

extern u8 *Unit_GetProperty(s32 unit, s32 propertyId);
extern void BitArray_Set(u8 *bitArray, s32 bitIndex, s32 bitValue);

static inline BOOL chk(s32 unit, u32 unitFlagMask)
{
    return ((u32)Unit_GetProperty(unit, 8) & unitFlagMask) != 0;
}

void Unit_ApplyEventTemplateBattleState(s32 unit, EventUnitBattleStateTemplateView *eventTemplate, u32 eventTemplateIndex)
{
    u8 *unitFlagBits;
    BattleSlot *battleSlot;
    s32 skipSlotValueInitialization;

    if (chk(unit, 0x40) != 0) {
        return;
    }
    unitFlagBits = Unit_GetProperty(unit, 0x27);
    if (eventTemplate->flag0x1fSet) BitArray_Set(unitFlagBits, 0x1f, 1);
    if (eventTemplate->flag0xdSet) BitArray_Set(unitFlagBits, 0xd, 1);
    if (eventTemplate->flag0x2eSet) BitArray_Set(unitFlagBits, 0x2e, 1);
    if (eventTemplate->flag0xcSet) BitArray_Set(unitFlagBits, 0xc, 1);
    if (eventTemplate->flag0x20Set) BitArray_Set(unitFlagBits, 0x20, 1);
    battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
    battleSlot->eventTemplateIndexPlusOne = eventTemplateIndex + 1;
    battleSlot->aiProgramIndex = eventTemplate->aiProgramIndex;
    if (eventTemplate->flag0x1fSet) battleSlot->statusCounters[SystemData_GetUnitFlagRecord(0x1f)->counterIndex] = 1;
    if (eventTemplate->flag0x2eSet) battleSlot->statusCounters[SystemData_GetUnitFlagRecord(0x2e)->counterIndex] = 1;
    if (eventTemplate->flag0x20Set) battleSlot->statusCounters[SystemData_GetUnitFlagRecord(0x20)->counterIndex] = 1;
    skipSlotValueInitialization = 0;
    if (chk(unit, 0x20)) {
        if (chk(unit, 0x1000)) {
            skipSlotValueInitialization = 1;
        }
    }
    if (skipSlotValueInitialization != 0) {
        return;
    }
    battleSlot->unk_04 = (u32)Unit_GetProperty(unit, 0x1d);
    battleSlot->unk_06 = 0;
}
