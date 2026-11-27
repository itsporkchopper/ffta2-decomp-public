#include "types.h"

typedef struct {
    u8 pad[0x44];
    u16 tab[5];
} O;

u32 Unit_EquipmentArrayContainsId(O *o, u32 v)
{
    u32 i;
    if (o == 0) return 0;
    i = 0;
    goto cond;
body:
    if (v == o->tab[i]) return 1;
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
