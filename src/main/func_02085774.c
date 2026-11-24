#include "types.h"

extern s32 func_02085258(s32);
extern s32 Msg_GetString(s32, u8 **, s32);
extern s32 func_0204a968(s32, s32);
extern s32 func_0204a954(s32);

s32 func_02085774(s32 id)
{
    u8 *s;
    u32 i;
    u32 n;
    n = func_02085258(id);
    Msg_GetString(id, &s, 0);
    i = 0;
    goto cond;
body:
    if (func_0204a968(*s, 7) != 0) {
        return 1;
    }
    if (func_0204a954(*s) != 0) {
        i++;
        s++;
    }
    i++;
    s++;
cond:
    if (i < n) goto body;
    return 0;
}
