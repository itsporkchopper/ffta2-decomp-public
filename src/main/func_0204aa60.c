#include "types.h"
extern BOOL func_0204a954(u32 v);
extern BOOL func_0204a968(u32 v, s32 w);
extern u32 func_0204a9a0(u8 *p);
extern u8 *func_020fa2ac(u32 a, u32 *b);
s32 func_0204aa60(u8 *s)
{
    s32 i = 0;
    s32 n = 0;
    u32 c = s[0];
    u32 x;
    goto cond;
body:
    if (func_0204a954(c) == 0) {
        n++;
    } else if (func_0204a968(c, 10)) {
        n += func_0204aa60(func_020fa2ac(func_0204a9a0(s + i), &x));
    } else if (func_0204a968(c, 11)) {
        n++;
    }
    if (func_0204a954(c)) i++;
    i++;
    c = s[i];
cond:
    if (c != 0 && !func_0204a968(c, 0) && !func_0204a968(c, 1)) goto body;
    return n;
}
