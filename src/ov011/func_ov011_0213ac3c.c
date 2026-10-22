#include "types.h"

typedef struct { u8 pad[0x218]; u8 *st; } Obj;

extern s32 func_020ca3f8(u8 *, u8 *);
extern s32 func_020ca7b4(void *, u32, u32, u32);

s16 func_ov011_0213ac3c(Obj *o, u32 flags)
{
    u8 *st = o->st;
    u8 a;
    u8 b;
    if (flags & 5) {
        if (func_020ca3f8(&a, &b) != 0) {
            s32 r = func_020ca7b4(st + 0x40, a, b, 4);
            if (r != -1) {
                return r;
            }
        }
    }
    return -1;
}
