#include "types.h"

extern s32 WM_StartDataSharing(s32 a, s32 b, s32 c, s32 d, s32 e);

s32 WM_StartKeySharing(s32 a, s32 b)
{
    return WM_StartDataSharing(a, b, 0xffff, 2, 1);
}
