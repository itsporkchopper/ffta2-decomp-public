#include "types.h"
extern s32 func_02090384(void *out, s32 a, s32 b);
extern BOOL func_020442dc(void *p);
BOOL func_02044308(s32 a, s32 b) {
    u8 buf[12];
    if (func_02090384(buf, a, b) == 0) return 0;
    return func_020442dc(buf);
}
