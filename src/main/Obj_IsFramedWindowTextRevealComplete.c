#include "types.h"

typedef struct O { u8 pad0[0x300]; s16 pad300[0x54 / 2]; s16 ids[10]; } O;
extern s32 func_0204cb84(s32 id);

s32 Obj_IsFramedWindowTextRevealComplete(O *o)
{
    s32 i = 0;
    goto cond;
body:
    if (o->ids[i] != -1) {
        if (func_0204cb84(o->ids[i]) == 0) return 0;
    }
    i++;
cond:
    if (i < 10) goto body;
    return 1;
}
