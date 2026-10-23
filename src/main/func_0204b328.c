#include "types.h"

extern s32 func_0204a954(void);
extern s32 func_0204a968(u32 c, s32 m);

u8 *func_0204b328(u8 *s)
{
    s32 i = 0;
    goto cond;
body:
    if (func_0204a954() != 0) {
        if (func_0204a968(s[i], 1) != 0) {
            return 0;
        }
        if (func_0204a968(s[i], 0) != 0) {
            if (func_0204a968(s[i + 2], 1) == 0) {
                if (s[i + 2] != 0) {
                    return s + (i + 2);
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
