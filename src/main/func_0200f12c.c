#include "types.h"
u32 func_0200f12c(u32 v) {
    s32 i;
    s32 sh;
    u32 sum;
    s32 j;
    s32 sh2;
    u32 mul;
    sum = i = sh = 0;
    do {
        if (((v >> sh) & 0xf) >= 10) return 0;
        i++;
        sh += 4;
    } while (i < 8);
    j = sh2 = 0;
    mul = 1;
    do {
        sum += mul * ((v >> sh2) & 0xf);
        mul = mul * 10;
        j++;
        sh2 += 4;
    } while (j < 8);
    return sum;
}
