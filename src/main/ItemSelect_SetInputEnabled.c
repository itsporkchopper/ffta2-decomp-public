#include "types.h"
typedef struct {
    u8 pad[0x80];
    u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1;
    u8 pad2[0x3fc - 0x84];
    void *p3fc;
} O;
extern void ItemSelect_SetListInputEnabled(void *p, s32 a);
void ItemSelect_SetInputEnabled(O *o, s32 a){ if (o == 0) return; o->f5 = (a == 0); ItemSelect_SetListInputEnabled(o->p3fc, a);}
