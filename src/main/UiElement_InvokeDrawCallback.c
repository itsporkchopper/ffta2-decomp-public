#include "types.h"
typedef struct O {
    u8 pad[0xc];
    s16 fc;
    s16 fe;
    s16 f10;
    s16 f12;
    u32 f14;
    void (*f18)(u32, s32, s32, u32, struct O *, u32);
    u8 f1c;
} O;
void UiElement_InvokeDrawCallback(O *o, u32 a)
{
    s32 x = o->fc;
    s32 y = o->fe;
    if (o->f1c & 1) {
        x = (s16)(x + o->f10);
    }
    if (o->f1c & 2) {
        y = (s16)(y + o->f12);
    }
    o->f18(o->f14, x, y, 0, o, a);
}
