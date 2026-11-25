#include "types.h"

typedef struct Obj {
    u8 pad0[0x80];
    u8 f80;
    u8 pad81[7];
    s32 f88_0 : 17;
    s32 f88_17 : 1;
} Obj;

s32 UiTextPanel_GetStateCode(Obj *o)
{
    if (o == 0) return 0;
    if (o->f88_17 != 0) return 6;
    switch (o->f80) {
    case 0: return 2;
    case 1: return 3;
    case 2: return 4;
    case 3: return 5;
    }
    return 0;
}
