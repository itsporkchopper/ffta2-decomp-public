#include "types.h"
typedef struct { u8 pad[0xc]; u16 hc; } A;
extern A *func_020cb14c(s32 k);
extern s32 func_020b5980(u32 o, s32 k);
extern s32 func_020635d0(u32 o, s32 k);
u32 func_02062e9c(u32 o, s32 k)
{
    A *a = func_020cb14c(k);
    if (func_020b5980(o, 2) != 0) return 0xff;
    if (func_020635d0(o, 9) != 0 || func_020635d0(o, 0x18) != 0) return 0xff;
    return a->hc;
}
