#include "types.h"
typedef struct { u8 pad[0xc]; u16 hc; u16 he; } A;
typedef struct { u8 pad[0x20]; u32 lo : 2; u32 f : 1; } B;
extern A *func_020cb14c(s32 k);
extern B *func_020cb068(s32 k);
extern s32 func_020b5980(u32 o, s32 k);
extern u32 func_020b6140(u32 o, s32 k);
extern s32 Unit_TestFlag(u32 o, s32 k);
u32 func_02062df8(u32 o, s32 k)
{
    A *a = func_020cb14c(k);
    B *b = func_020cb068(k);
    if (func_020b5980(o, 2) != 0) return 0xff;
    if (func_020b6140(o, 0x8b) != 0) {
        if (b->f) return 0x13;
    }
    if (Unit_TestFlag(o, 9) != 0 || Unit_TestFlag(o, 0x18) != 0) {
        if (a->he != 0x13) return 0xff;
    }
    return a->he;
}
