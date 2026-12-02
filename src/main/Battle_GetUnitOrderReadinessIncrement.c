#include "types.h"

typedef struct UnitOrderRecord {
    u32 id;
    s16 h4;
    u8 flag16Counter, flag17Counter, b8, b9, ba;
} UnitOrderRecord;

extern s32 Unit_GetBaseReadinessIncrement(u32 id);
extern s32 Unit_TestFlag(u32 unit, s32 flagIndex);
extern s32 Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 SaveData_GetByteVariable(s32 variableIndex);

static inline s32 chk(u32 id, s32 flagMask)
{
    return (Unit_GetProperty(id, 8) & flagMask) != 0;
}

s32 Battle_GetUnitOrderReadinessIncrement(UnitOrderRecord *orderRecord)
{
    s32 readinessIncrement, scaleDirection;
    u32 id;
    s32 selectionBonusEligible, x, w;

    readinessIncrement = Unit_GetBaseReadinessIncrement(orderRecord->id);
    scaleDirection = 0;
    if (orderRecord->flag16Counter != 0) scaleDirection++;
    if (orderRecord->flag17Counter != 0) scaleDirection--;
    if (Unit_TestFlag(orderRecord->id, 0x23) != 0) scaleDirection--;
    if (scaleDirection > 0) readinessIncrement = (s16)(readinessIncrement * 2);
    else if (scaleDirection < 0) readinessIncrement = readinessIncrement >> 1;

    if (readinessIncrement != 0) {
        id = orderRecord->id;
        x = 0;
        selectionBonusEligible = 1;
        w = 0;
        if (!chk(id, 1)) {
            if (!chk(id, 4)) w = 1;
        }
        if (w != 0) {
            if (!chk(id, 0x20)) x = 1;
        }
        if (x == 0) {
            if (Unit_GetProperty(id, 4) != 2) selectionBonusEligible = 0;
        }
        if (selectionBonusEligible != 0) {
            switch (SaveData_GetByteVariable(0x171)) {
            case 0xb: readinessIncrement = (s16)(readinessIncrement + 2); break;
            case 0xc: readinessIncrement = (s16)(readinessIncrement + 4); break;
            case 0xd: readinessIncrement = (s16)(readinessIncrement + 6); break;
            case 0xe: readinessIncrement = (s16)(readinessIncrement + 8); break;
            case 0xf: readinessIncrement = (s16)(readinessIncrement + 10); break;
            }
        }
    }
    return readinessIncrement;
}
