#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211c058[];
extern void SaveData_SetByteVariable(u32, u32);
s32 func_0203bdc8(S *s)
{
    s32 a, b;
    if (s->f2d8 != 0) *(s32 *)0 = 1;
    func_01ff9218(s, data_0211c058, &a, &b);
    SaveData_SetByteVariable((u16)a, (u8)b);
    return 2;
}
