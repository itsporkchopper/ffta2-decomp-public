#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dcd8[];
extern s32 func_0209235c(s16, s16);
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s16, s16, s16);
extern void func_0206dd94(s32, s32, s32);
extern void func_0206ddd4(s32, s32, s32);
s32 func_020d8778(void *s)
{
    s32 a, b, c, d, e;
    s16 x, y, z;
    ScriptVm_ReadArguments(s, data_0211dcd8, &a, &b, &c, &d, &e);
    if (b < 0) b = func_0209235c(a, c);
    Map_ProjectWorldPosition(&x, &y, &z, a, b, c);
    switch (e) {
    case 0: func_0206dd94(x - 0x80, y - 0x78, d); break;
    case 1: func_0206ddd4(x - 0x80, y - 0x78, d); break;
    }
    return 2;
}
