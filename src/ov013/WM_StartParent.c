#include "types.h"

extern s32 WMi_StartParentEx(s32 a, s32 b);

s32 WM_StartParent(s32 a)
{
    return WMi_StartParentEx(a, 1);
}
