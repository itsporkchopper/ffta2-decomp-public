#include "types.h"
extern BOOL func_0204a954(u32 v);
extern BOOL func_0204a968(u32 v, s32 w);
s32 func_0204ab30(u8 *s)
{
    s32 i = 0;
    while (s[i] != 0 && !func_0204a968(s[i], 0) && !func_0204a968(s[i], 1)) {
        if (func_0204a954(s[i])) i++;
        i++;
    }
    return i;
}
