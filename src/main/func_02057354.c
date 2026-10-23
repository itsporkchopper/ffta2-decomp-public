#include "types.h"
typedef struct { u8 pad[0x371]; u8 f371; u8 pad2[0xe]; u32 f380; } O;
extern O *func_02053150(void);
extern s32 func_020836e8(u32 a, u32 b);
u32 func_02057354(void)
{
    O *o = func_02053150();
    if (o != 0) {
        if (o->f380 != 0) {
            if (func_020836e8(o->f380, *(u16 *)((u8 *)o + (o->f371 - 1) * 2 + 0x37c) << 5) != 0) return 0;
        }
        o->f380 = 0;
        return 1;
    }
    return 1;
}
