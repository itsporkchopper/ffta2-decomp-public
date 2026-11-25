#include "types.h"

typedef struct Obj {
    u8 pad0[0x88];
    s32 pad : 17;
    s32 f88_17 : 1;
} Obj;

s32 UiTextPanel_IsInUse(Obj *o)
{
    if (o == 0) return 0;
    return o->f88_17 == 0;
}
