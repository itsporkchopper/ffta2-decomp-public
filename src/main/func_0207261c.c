#include "types.h"
extern s32 func_0204164c(s32 a, s32 b);
extern s32 func_020415ec(s32 a, s32 b);
extern void func_0201f188(s32 a);
typedef struct { u8 pad[0x3c]; s32 f3c; s32 f40; s32 f44; } O;
void func_0207261c(O *o, s32 k)
{
    if (func_0204164c(o->f40, k) != 0) {
        o->f40 = func_020415ec(o->f40, k);
    } else if (func_0204164c(o->f44, k) != 0) {
        o->f44 = func_020415ec(o->f44, k);
    } else {
        o->f3c = func_020415ec(o->f3c, k);
    }
    func_0201f188(k);
}
