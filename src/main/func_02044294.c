#include "types.h"
extern s32 Map_GetTileInfo(void *out, s32 a, s32 b);
extern BOOL func_02044270(void *p);
BOOL func_02044294(s32 a, s32 b) {
    u8 buf[12];
    if (Map_GetTileInfo(buf, a, b) == 0) return 0;
    if (func_02044270(buf) != 0) return 1;
    return 0;
}
