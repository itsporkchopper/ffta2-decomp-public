#include "types.h"

extern void **Battle_GetUnitTable(void);
extern u8 *Unit_GetProperty(void *p, u32 n);

void *func_020ba268(u32 a, u32 b)
{
    void **tab;
    u8 *t;
    s32 i;

    tab = Battle_GetUnitTable();
    i = 0;
    goto cond;
body:
    if (tab[i] != 0) {
        t = Unit_GetProperty(tab[i], 1);
        if (t[8] == a && t[9] == b) return tab[i];
    }
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
