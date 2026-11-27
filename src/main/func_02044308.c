#include "types.h"
extern s32 Map_GetTileInfo(void *out, s32 a, s32 b);
extern BOOL func_020442dc(void *p);
BOOL func_02044308(s32 a, s32 b) {
    u8 buf[12];
    if (Map_GetTileInfo(buf, a, b) == 0) return 0;
    return func_020442dc(buf);
}
