#include "types.h"
extern s32 Text_GetControlCode(u32 v);
BOOL Text_ControlCodeEquals(u32 v, s32 w)
{
    return w == Text_GetControlCode(v);
}
