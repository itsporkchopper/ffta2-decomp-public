#include "types.h"
extern s32 func_02044b74(u8 *out, s32 a, s32 x, s32 y, s32 dx, s32 dy, s32 e, s32 f);
s32 func_02044c4c(u8 *out, s32 a, s32 x, s32 y, s32 e, s32 f) {
    s32 n;
    n = func_02044b74(out, a, x, y, 1, 0, e, f);
    return n + func_02044b74(out == 0 ? 0 : out + n * 2, a, x, y, 0, 1, e, f);
}
