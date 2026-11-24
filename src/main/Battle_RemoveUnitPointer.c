#include "types.h"

extern s32 *Battle_GetUnitTable(void);

void Battle_RemoveUnitPointer(s32 unit)
{
    s32 *battleUnits = Battle_GetUnitTable();
    s32 i;
    if (unit == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (unit == battleUnits[i]) {
            battleUnits[i] = 0;
            return;
        }
    i++;
cond:
    if (i < 18) goto body;
}
