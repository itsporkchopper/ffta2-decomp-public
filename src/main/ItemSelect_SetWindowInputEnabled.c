#include "types.h"

extern void ItemSelect_SetInputEnabled(void *p, s32 a);

void ItemSelect_SetWindowInputEnabled(u8 *o, s32 a)
{
    if (o == 0) return;
    if (o[0x7c] != 0x13) return;
    ItemSelect_SetInputEnabled(o, a);
}
