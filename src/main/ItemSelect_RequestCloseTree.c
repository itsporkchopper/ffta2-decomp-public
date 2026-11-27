#include "types.h"

typedef struct O O;
struct O {
    u8 pad0[0x7c];
    u8 f7c;
    u8 pad1[3];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    u8 pad2[1];
    u8 f85;
    u8 pad3[0x3f8 - 0x86];
    O *p3f8;
    O *p3fc;
    O *p400;
};

void ItemSelect_RequestCloseTree(O *o)
{
    if (o == 0) return;
    if (o->f2) return;
    if (o->f3) return;
    switch (o->f7c) {
    case 0x13:
        o->f85 = 0;
        if (o->p3f8 != 0) ItemSelect_RequestCloseTree(o->p3f8);
        if (o->p3fc != 0) ItemSelect_RequestCloseTree(o->p3fc);
        if (o->p400 != 0) ItemSelect_RequestCloseTree(o->p400);
        break;
    case 0x14:
    case 0x15:
        break;
    }
    o->f0 = 0;
    o->f1 = 1;
    o->f2 = 1;
}
