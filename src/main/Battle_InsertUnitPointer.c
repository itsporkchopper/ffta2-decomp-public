#include "types.h"

extern s32 *Battle_GetUnitTable(void);

void Battle_InsertUnitPointer(s32 unit)
{
    s32 *battleUnits = Battle_GetUnitTable();
    s32 battleUnitIndex;
    if (unit == 0) {
        return;
    }
    battleUnitIndex = 0;
    goto cond;
body:
    if (battleUnits[battleUnitIndex] == 0) {
            battleUnits[battleUnitIndex] = unit;
            return;
        }
    battleUnitIndex++;
cond:
    if (battleUnitIndex < 18) goto body;
}
