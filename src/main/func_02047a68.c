#include "types.h"
extern s32 func_020e02d4(s32 a);
extern s32 func_020e0934(void);
u32 func_02047a68(void)
{
    u32 r = 0;
    s32 v;
    v = func_020e02d4(r);
    if (v != 6 && v != 0 && v != 4) r = 1;
    v = func_020e02d4(1);
    if (v != 6 && v != 0 && v != 4) r = 2;
    v = func_020e0934();
    if (v != 6 && v != 0 && v != 4) r = 4;
    return r;
}
