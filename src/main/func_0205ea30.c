#include "types.h"

extern u32 ItemData_IsWeapon(u32 a);

typedef struct {
    u8 pad[0x44];
    u16 tab[5];
} O;

void func_0205ea30(O *o)
{
    u32 i;
    i = 0;
    goto cond;
body:
    if (ItemData_IsWeapon(o->tab[i]) != 0) {
        o->tab[i] = 0;
    }
    i++;
cond:
    if (i < 5) goto body;
}
