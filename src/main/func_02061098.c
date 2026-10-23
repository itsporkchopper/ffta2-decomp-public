#include "types.h"

typedef struct O {
    u32 id;
    s16 h4;
} O;

extern s32 func_02060f18(O *o);
extern u8 *func_020b4e18(u32 a, s32 b);

void func_02061098(O *o, s32 flag)
{
    o->h4 = o->h4 + func_02060f18(o);
    if (flag == 0) return;
    *(s16 *)(func_020b4e18(o->id, 1) + 0x12) = o->h4;
}
