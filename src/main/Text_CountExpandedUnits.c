#include "types.h"
extern BOOL Text_IsControlCode(u32 v);
extern BOOL Text_ControlCodeEquals(u32 v, s32 w);
extern u32 Text_GetControlArgument(u8 *p);
extern u8 *func_020fa2ac(u32 a, u32 *b);
s32 Text_CountExpandedUnits(u8 *s)
{
    s32 i = 0;
    s32 n = 0;
    u32 c = s[0];
    u32 x;
    goto cond;
body:
    if (Text_IsControlCode(c) == 0) {
        n++;
    } else if (Text_ControlCodeEquals(c, 10)) {
        n += Text_CountExpandedUnits(func_020fa2ac(Text_GetControlArgument(s + i), &x));
    } else if (Text_ControlCodeEquals(c, 11)) {
        n++;
    }
    if (Text_IsControlCode(c)) i++;
    i++;
    c = s[i];
cond:
    if (c != 0 && !Text_ControlCodeEquals(c, 0) && !Text_ControlCodeEquals(c, 1)) goto body;
    return n;
}
