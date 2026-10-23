#include "types.h"

extern BOOL FS_LoadOverlayInfo(void *o, u32 a, u32 b);
extern BOOL func_02041cb4(void *o);
extern void FS_StartOverlay(void *o);

BOOL func_02041d78(u32 a, u32 b)
{
    u8 o[0x2c];
    if (!FS_LoadOverlayInfo(o, a, b)) {
        return 0;
    }
    if (!func_02041cb4(o)) {
        return 0;
    }
    FS_StartOverlay(o);
    return 1;
}
