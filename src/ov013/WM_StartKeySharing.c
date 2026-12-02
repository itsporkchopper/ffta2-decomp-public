#include "types.h"

extern s32 WM_StartDataSharing(s32 a, s32 b, s32 c, s32 d, s32 e);

s32 WM_StartKeySharing(s32 dataSharingInfo, s32 port)
{
    return WM_StartDataSharing(dataSharingInfo, port, 0xffff, 2, 1);
}
