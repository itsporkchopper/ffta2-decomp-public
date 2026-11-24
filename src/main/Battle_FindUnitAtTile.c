#include "types.h"

extern void **Battle_GetUnitTable(void);
extern u8 *Unit_GetProperty(void *p, u32 n);

void *Battle_FindUnitAtTile(u32 tileX, u32 tileY)
{
    void **battleUnits;
    u8 *battleSlot;
    s32 i;

    battleUnits = Battle_GetUnitTable();
    i = 0;
    goto cond;
body:
    if (battleUnits[i] != 0) {
        battleSlot = Unit_GetProperty(battleUnits[i], 1);
        if (battleSlot[8] == tileX && battleSlot[9] == tileY) return battleUnits[i];
    }
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
