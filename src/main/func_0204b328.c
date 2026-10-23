#include "types.h"
#pragma opt_common_subs off

extern s32 func_0204a954(void);
extern s32 func_0204a968(u32 c, s32 m);

static inline s32 t1(u32 c) { return func_0204a968(c, 1); }
static inline s32 t0(u32 c) { return func_0204a968(c, 0); }

u8 *func_0204b328(u8 *s)
{
    s32 i = 0;
    s32 j;
    goto cond;
body:
    if (func_0204a954() != 0) {
        if (t1(s[i]) != 0) {
            return 0;
        }
        if (t0(s[i]) != 0) {
            j = i + 2;
            if (t1(s[j]) == 0) {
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
