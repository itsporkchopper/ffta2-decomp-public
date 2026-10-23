#include "types.h"

extern s32 func_020b5424(s32, s32);
extern s32 func_02042924(s32, s32, s32);
extern void func_0206e0bc(s32, s32, s32, s32);
extern s32 func_0206eb8c(s32);

s32 func_0209703c(s32 a, s32 x, s32 y)
{
    s16 py;
    s16 px;
    px = x * 32 + 16;
    py = y * 32 + 16;
    func_0206e0bc(a, px, func_02042924(px, py, func_020b5424(a, 0x45)), py);
    return func_0206eb8c(a);
}
