#include "types.h"

extern void func_02009544(const s32 *src, s32 *dst);

void func_02001f20(const s32 *src, s32 *dst, s32 x, s32 y, s32 z) {
    if (src != dst) {
        func_02009544(src, dst);
    }
    dst[12] = src[12] + (s32)(((s64)x * src[0] + (s64)y * src[4] + (s64)z * src[8]) >> 12);
    dst[13] = src[13] + (s32)(((s64)x * src[1] + (s64)y * src[5] + (s64)z * src[9]) >> 12);
    dst[14] = src[14] + (s32)(((s64)x * src[2] + (s64)y * src[6] + (s64)z * src[10]) >> 12);
    dst[15] = src[15] + (s32)(((s64)x * src[3] + (s64)y * src[7] + (s64)z * src[11]) >> 12);
}
