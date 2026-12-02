#include "types.h"

u32 UiWindow_GetRequestChoiceIndex(u8 *requestWindow)
{
    if (requestWindow == 0) return 0;
    if (requestWindow[0x80] != 0x81) return 0;
    return *(u16 *)(requestWindow + 0xfa);
}
