#include "types.h"

extern s32 data_02125fdc;
extern s32 func_0210cf9c(u16 *p);
extern void OS_ReleaseLockID(u32 a);

s32 func_0201e4f8(void)
{
    u16 v;
    if (data_02125fdc == 0) {
        if (func_0210cf9c(&v) < 0) {
            data_02125fdc = 1;
        }
        OS_ReleaseLockID(v);
        v = 0;
    }
    return data_02125fdc;
}
