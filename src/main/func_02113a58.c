#include "types.h"
extern s32 SaveData_GetByteVariable(s32 a);
extern void func_02091a9c(void);
s32 func_02113a58(s32 a)
{
    s32 r = SaveData_GetByteVariable(a);
    func_02091a9c();
    return r;
}
