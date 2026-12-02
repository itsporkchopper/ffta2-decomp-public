#include "types.h"

extern void OS_GetOwnerInfo(void *dst);
extern void Language_SetResourceIndex(s32 resourceLanguageIndex);

s32 Language_InitializeResourceIndexFromOwnerInfo(void)
{
    u8 buf[0x54];
    s32 r;
    OS_GetOwnerInfo(buf);
    r = 0;
    switch (buf[0]) {
    case 1:
        r = 0;
        break;
    case 2:
        r = 3;
        break;
    case 3:
        r = 1;
        break;
    case 5:
        r = 2;
        break;
    }
    if (r == 1) r = 0;
    Language_SetResourceIndex(r);
    return r;
}
