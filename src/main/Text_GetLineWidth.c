#include "types.h"

extern s32 func_02085318();
extern s32 Text_IsControlCode(s32);
extern s32 Text_ControlCodeEquals(s32, s32);

u8 Text_GetLineWidth(u8 *p)
{
    u32 i = 0;
    u32 sum = 0;
    if (p == 0) {
        return 0;
    }
    goto cond;
body:
    sum += func_02085318(p + i, 0);
    if (Text_IsControlCode(p[i]) != 0) {
        i++;
    }
    i++;
cond:
    if (p[i] != 0 && Text_ControlCodeEquals(p[i], 0) == 0 && Text_ControlCodeEquals(p[i], 1) == 0) goto body;
    return sum;
}
