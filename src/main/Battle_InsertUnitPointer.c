#include "types.h"

extern s32 *Battle_GetUnitTable(void);

void Battle_InsertUnitPointer(s32 unit)
{
    s32 *battleUnits = Battle_GetUnitTable();
    s32 i;
    if (unit == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (battleUnits[i] == 0) {
            battleUnits[i] = unit;
            return;
        }
    i++;
cond:
    if (i < 18) goto body;
}
