#include "types.h"

void MTX_ScaleApply44(const s32 *src, s32 *dst, s32 scaleX, s32 scaleY, s32 scaleZ) {
    dst[0] = ((s64)scaleX * src[0]) >> 12;
    dst[1] = ((s64)scaleX * src[1]) >> 12;
    dst[2] = ((s64)scaleX * src[2]) >> 12;
    dst[3] = ((s64)scaleX * src[3]) >> 12;
    dst[4] = ((s64)scaleY * src[4]) >> 12;
    dst[5] = ((s64)scaleY * src[5]) >> 12;
    dst[6] = ((s64)scaleY * src[6]) >> 12;
    dst[7] = ((s64)scaleY * src[7]) >> 12;
    dst[8] = ((s64)scaleZ * src[8]) >> 12;
    dst[9] = ((s64)scaleZ * src[9]) >> 12;
    dst[10] = ((s64)scaleZ * src[10]) >> 12;
    dst[11] = ((s64)scaleZ * src[11]) >> 12;
    if (src != dst) {
        s32 a = src[13];
        s32 b = src[12];
        dst[12] = b;
        dst[13] = a;
        a = src[15];
        b = src[14];
        dst[14] = b;
        dst[15] = a;
    }
}
