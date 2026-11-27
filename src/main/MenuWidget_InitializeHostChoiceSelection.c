#include "types.h"
typedef struct { u8 b0; } T;
typedef struct { u8 f : 1; u8 b : 7; u8 pad[5]; } E;
extern struct { u32 pad; T *p; } data_02131b7c;
extern void func_ov007_0213e530(void *);
#pragma opt_strength_reduction off
void MenuWidget_InitializeHostChoiceSelection(u8 *o)
{
    E *e;
    s32 i;
    func_ov007_0213e530(o + 0x88);
    if (data_02131b7c.p->b0 != 6) return;
    data_02131b7c.p->b0 = 4;
    i = 0;
    goto cond;
body:
    if (((E *)(o + 0x8a))[i].f) {
        data_02131b7c.p->b0 = ((E *)(o + 0x8a))[i].b;
        return;
    }
    i++;
cond:
    if (i < *(volatile u8 *)(o + 0x88)) goto body;
}
