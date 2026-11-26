#include "types.h"

typedef struct O {
    u32 pad[2];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
    s16 s;
    s16 t;
} O;
typedef struct P {
    u32 pad[3];
    s16 s;
    s16 t;
} P;

extern O *UiElement_FindById(void *a, u32 b);
extern void MenuWidget_ApplyImageStyle(O *o, u32 v);

void MenuWidget_SetContentPanelVariant(u8 *a, u32 b, u32 c)
{
    s32 f = 0;
    O *o;
    if (a == 0) {
        return;
    }
    a[0x84] = b;
    *(u16 *)(a + 0x86) = c;
    o = UiElement_FindById(a + 0x24, 0x51);
    if (b == 7) {
        MenuWidget_ApplyImageStyle(o, c);
        f = 1;
    }
    o->f = f;
    if (f != 0) {
        P *p = (P *)UiElement_FindById(a + 0x24, 0x2f);
        P *q = (P *)UiElement_FindById(a + 0x24, 0x52);
        p->s = q->s;
        p->t = q->t;
    }
}
