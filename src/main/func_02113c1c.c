#include "types.h"
extern s32 SaveData_GetByteVariable(s32 a);
extern s32 func_020f0078(s32 a, s32 b);
extern void func_02091a9c(void);
s32 func_02113c1c(void)
{
    s32 v = 0x14 - SaveData_GetByteVariable(3);
    s32 r = func_020f0078(v / 4 + 0x74, v & 3);
    func_02091a9c();
    return r;
}
