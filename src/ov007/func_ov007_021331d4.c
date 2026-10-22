#include "types.h"

extern u32 func_020b4e18(u32 a, u32 b);
extern s32 func_020b99cc(u32 a, u32 b, u32 c);

extern float func_020195a4(u32 v);

float func_ov007_021331d4(u32 a)
{
    float r;
    if (a == 0) {
        return 0;
    }
    r = func_020195a4(func_020b4e18(a, 0x1e)) / 10.0f;
    r = r + func_020195a4(func_020b4e18(a, 0x20)) / 10.0f;
    r = r + (float)func_020b99cc(a, 0, 0x21) / 10.0f;
    r = r + (float)func_020b99cc(a, 0, 0x22) / 10.0f;
    r = r + (float)func_020b99cc(a, 0, 0x23) / 10.0f;
    r = r + (float)func_020b99cc(a, 0, 0x24) / 10.0f;
    return r / 6.0f;
}
