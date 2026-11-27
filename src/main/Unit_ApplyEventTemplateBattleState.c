#include "types.h"

typedef struct {
    u8 pad[0xd];
    u8 aiProgramIndex;
    u8 pad1[0x3a - 0xe];
    u8 p0 : 4;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 f6 : 1;
    u8 f7 : 1;
    u8 g0 : 1;
} EventUnitBattleStateTemplateView;
typedef struct {
    u8 pad[4];
    u16 h4;
    u16 h6;
    u8 pad8[0x18 - 8];
    u16 aiProgramIndex;
    u8 pad1a[3];
    u8 eventTemplateIndexPlusOne;
    u8 pad1e[6];
    u8 flagCounterPrefix[1];
} EventTemplateBattleSlotPrefixView;
typedef struct { u8 pad[7]; u8 flagCounterIndex; } UnitFlagCounterIndexRecordView;

extern u8 *Unit_GetProperty(s32 unit, s32 propertyId);
extern void BitArray_Set(u8 *bitArray, s32 bitIndex, s32 bitValue);
extern UnitFlagCounterIndexRecordView *SystemData_GetUnitFlagRecord(s32 flagId);

static inline BOOL chk(s32 unit, u32 unitFlagMask)
{
    return ((u32)Unit_GetProperty(unit, 8) & unitFlagMask) != 0;
}

void Unit_ApplyEventTemplateBattleState(s32 unit, EventUnitBattleStateTemplateView *eventTemplate, u32 eventTemplateIndex)
{
    u8 *unitFlagBits;
    EventTemplateBattleSlotPrefixView *battleSlot;
    s32 skipSlotValueInitialization;

    if (chk(unit, 0x40) != 0) {
        return;
    }
    unitFlagBits = Unit_GetProperty(unit, 0x27);
    if (eventTemplate->f4) BitArray_Set(unitFlagBits, 0x1f, 1);
    if (eventTemplate->f5) BitArray_Set(unitFlagBits, 0xd, 1);
    if (eventTemplate->f6) BitArray_Set(unitFlagBits, 0x2e, 1);
    if (eventTemplate->f7) BitArray_Set(unitFlagBits, 0xc, 1);
    if (eventTemplate->g0) BitArray_Set(unitFlagBits, 0x20, 1);
    battleSlot = (EventTemplateBattleSlotPrefixView *)Unit_GetProperty(unit, 1);
    battleSlot->eventTemplateIndexPlusOne = eventTemplateIndex + 1;
    battleSlot->aiProgramIndex = eventTemplate->aiProgramIndex;
    if (eventTemplate->f4) battleSlot->flagCounterPrefix[SystemData_GetUnitFlagRecord(0x1f)->flagCounterIndex] = 1;
    if (eventTemplate->f6) battleSlot->flagCounterPrefix[SystemData_GetUnitFlagRecord(0x2e)->flagCounterIndex] = 1;
    if (eventTemplate->g0) battleSlot->flagCounterPrefix[SystemData_GetUnitFlagRecord(0x20)->flagCounterIndex] = 1;
    skipSlotValueInitialization = 0;
    if (chk(unit, 0x20)) {
        if (chk(unit, 0x1000)) {
            skipSlotValueInitialization = 1;
        }
    }
    if (skipSlotValueInitialization != 0) {
        return;
    }
    battleSlot->h4 = (u32)Unit_GetProperty(unit, 0x1d);
    battleSlot->h6 = 0;
}
