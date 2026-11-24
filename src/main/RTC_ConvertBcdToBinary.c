#include "types.h"
u32 RTC_ConvertBcdToBinary(u32 v) {
    s32 i;
    s32 sh;
    u32 sum;
    u32 mul;
    s32 sh2;
    s32 j;

    sh = i = sum = 0;
    do {
        if (((v >> sh) & 0xf) >= 10) return 0;
        i++;
        sh += 4;
    } while (i < 8);

    sh2 = j = 0;
    mul = 1;
    do {
        sum += mul * ((v >> sh2) & 0xf);
        mul = mul * 10;
        j++;
        sh2 += 4;
    } while (j < 8);
    return sum;
}
