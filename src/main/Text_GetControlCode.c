#include "types.h"
extern BOOL Text_IsControlCode(u32 v);
s32 Text_GetControlCode(u32 v)
{
    if (Text_IsControlCode(v)) return v & 0x1f;
    return -1;
}
