#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern BOOL func_020bae78(u8 *o, s32 id);
BOOL func_020bb110(s32 id) {
    u8 *o = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (func_020bae78(o, id) != 0) return 1;
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
    return 0;
}
