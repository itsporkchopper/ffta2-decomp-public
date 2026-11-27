#include "types.h"

typedef struct O {
    u8 pad0[0x1a4];
    s32 f1a4;
    u8 pad1a8[0x270 - 0x1a8];
    u32 pad_b : 2;
    u32 b2 : 1;
    u8 pad274[0x288 - 0x274];
    s32 f288;
    u8 pad28c[0x318 - 0x28c];
    u8 s318[4];
    u8 pad31c[0x388 - 0x31c];
    s32 f388;
} O;
extern void Obj_DrawWindowFrame(O *o, s32 v);
extern void Obj_DrawChoiceIndicators(void *p, s32 v);

void Obj_DrawFramedWindow(O *o)
{
    if (o->f388 != 1) {
        Obj_DrawWindowFrame(o, 200);
    }
    if (o->f288 != 7) return;
    if (o->f1a4 != 3 && o->f1a4 < 7) return;
    if (o->b2 != 1) return;
    Obj_DrawChoiceIndicators(o->s318, 100);
}
