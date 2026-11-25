#include "types.h"

extern s32 WM_EndDataSharing(s32 a);

s32 WM_EndKeySharing(s32 a)
{
    return WM_EndDataSharing(a);
}
