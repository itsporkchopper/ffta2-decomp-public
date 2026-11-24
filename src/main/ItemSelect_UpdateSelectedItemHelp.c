#include "types.h"

typedef struct {
    u8 pad[0x3fc];
    void *f3fc;
    void *f400;
} O;

extern u32 ItemSelect_GetSelectedItem(void *p);
extern void ItemSelect_SetItemHelp(void *p, u32 v);

void ItemSelect_UpdateSelectedItemHelp(O *o)
{
    void *a = o->f3fc;
    if (a == 0 || o->f400 == 0) return;
    ItemSelect_SetItemHelp(o->f400, ItemSelect_GetSelectedItem(a));
}
