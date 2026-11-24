#include "types.h"
extern s32 Text_IsControlCode();
extern void Text_GetControlArgument();
extern s32 Text_GetControlCode();
extern s32 EventMessage_GetTokenAdvance();
u32 EventMessage_MeasureMaxLineWidth(u32 n, u8 *s)
{
    u32 max = 0;
    u32 cur = 0;
    u32 i = 0;
    u32 z1 = 0, z2 = 0, z3 = 0;
    goto cond;
body:
    if (s[i] == 0) {
        if (max < cur) max = cur;
        goto end;
    }
    if (Text_IsControlCode() == 0) {
        cur = (u8)(cur + EventMessage_GetTokenAdvance(s + i, z3));
        goto next2;
    }
    Text_GetControlArgument(s + i);
    switch (Text_GetControlCode(s[i])) {
    case 0:
    case 1:
        if (max < cur) max = cur;
        cur = z2;
        break;
    case 10: case 11: case 12: case 13: case 15:
        cur = (u8)(cur + EventMessage_GetTokenAdvance(s + i, z1));
        break;
    case 8:
        {
            s32 t = cur + 12;
            if ((s32)max < t) max = (u8)t;
            cur = 0;
        }
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 9: case 14:
        break;
    }
    i++;
next2:
    i++;
cond:
    if (i < n) goto body;
end:
    if (i == n && max == 0) max = cur;
    return max;
}
