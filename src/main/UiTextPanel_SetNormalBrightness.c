#include "types.h"

typedef struct Child {
    u8 pad0[8];
    u32 f8_0 : 27;
    u32 f8_27 : 1;
} Child;

typedef struct Obj {
    u8 pad0[0x28];
    Child **f28;
    u32 f2c;
    u8 pad30[0x58];
    u32 f88_0 : 18;
    u32 f88_18 : 1;
} Obj;

#pragma opt_rotateloops off
void UiTextPanel_SetNormalBrightness(Obj *o, s32 flag)
{
    Child *c;
    u32 i;
    u32 v;

    o->f88_18 = (flag == 0);
    for (i = 0; i < o->f2c; i++) {
        c = o->f28[i];
        switch (flag) {
        default:
            v = 0;
            break;
        case 0:
            v = 1;
        }
        c->f8_27 = v;
    }
}
