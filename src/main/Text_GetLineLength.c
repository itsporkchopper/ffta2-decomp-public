#include "types.h"
extern BOOL Text_IsControlCode(u32 v);
extern BOOL Text_ControlCodeEquals(u32 v, s32 w);
s32 Text_GetLineLength(u8 *s)
{
    s32 i = 0;
    while (s[i] != 0 && !Text_ControlCodeEquals(s[i], 0) && !Text_ControlCodeEquals(s[i], 1)) {
        if (Text_IsControlCode(s[i])) i++;
        i++;
    }
    return i;
}
