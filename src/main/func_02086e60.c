#include "types.h"

extern s32 data_0212eb3c[];
extern s32 data_0212eb44[];
extern s32 func_02019d3c(s32 a, s32 b);

s32 func_02086e60(s32 a, s32 b)
{
    return func_02019d3c(data_0212eb44[a - 1] - data_0212eb3c[a - 1], b + 1);
}
