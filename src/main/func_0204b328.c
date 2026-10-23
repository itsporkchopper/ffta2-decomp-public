#include "types.h"

extern s32 func_0204a954(void);
extern s32 func_0204a968(u32 c, s32 m);

#pragma opt_lifetimes off
u8 *func_0204b328(u8 *s)
{
    s32 c;
    s32 j;
    s32 b;
    s32 a;
    s32 i;
    i = 0;
    a = 1;
    c = 1;
    b = 0;
    goto cond;
body:
    if (func_0204a954() != 0) {
        if (func_0204a968(s[i], a) != 0) {
            return 0;
        }
        if (func_0204a968(s[i], b) != 0) {
            j = i + 2;
            if (func_0204a968(s[j], c) == 0) {
                if (s[j] != 0) {
                    return s + j;
                }
            }
            i++;
        }
        i++;
    }
cond:
    if (s[i] != 0) goto body;
    return 0;
}
