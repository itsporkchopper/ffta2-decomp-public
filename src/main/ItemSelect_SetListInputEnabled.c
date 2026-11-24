#include "types.h"

typedef struct {
    u8 pad[0x80];
    u32 f0 : 5;
    u32 f : 1;
    u8 pad2[0x1e8 - 0x84];
    void *f1e8;
} O;

extern void UiObj_SetHitTestEnabled(void *p, s32 v);

void ItemSelect_SetListInputEnabled(O *o, s32 v)
{
    if (o == 0) return;
    o->f = v == 0;
    UiObj_SetHitTestEnabled(o->f1e8, v);
}
