#include "unit_data.h"
#include "battle_context.h"

typedef struct UnitOrderRecord {
    u32 id;
    s16 readiness;
    u8 flag16Counter, flag17Counter, flag18Counter, flag4Set, isCurrentUnit;
} UnitOrderRecord;

extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Unit_TestFlag(s32 unit, s32 flagIndex);
extern BattleContext *Battle_GetContext(void);
extern s32 Unit_GetFlagCounterIfSet(s32 unit, s32 flagIndex, s32 counterIndex);

void Battle_InitializeUnitOrderRecord(UnitOrderRecord *orderRecord, s32 unit)
{
    s32 currentUnit;
    orderRecord->id = unit;
    orderRecord->readiness = Unit_GetBattleSlotProperty(unit, 0x32);
    orderRecord->flag4Set = Unit_TestFlag(unit, 4);
    currentUnit = Battle_GetContext()->currentUnit;
    orderRecord->isCurrentUnit = (currentUnit == unit);
    orderRecord->flag16Counter = Unit_GetFlagCounterIfSet(unit, 0x16, SystemData_GetUnitFlagRecord(0x16)->counterIndex);
    orderRecord->flag17Counter = Unit_GetFlagCounterIfSet(unit, 0x17, SystemData_GetUnitFlagRecord(0x17)->counterIndex);
    orderRecord->flag18Counter = Unit_GetFlagCounterIfSet(unit, 0x18, SystemData_GetUnitFlagRecord(0x18)->counterIndex);
}
