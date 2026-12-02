#include "types.h"

u8 *UiWindow_GetTextRequestDescriptor(u8 *requestWindow)
{
    if (requestWindow == 0) return 0;
    if (requestWindow[0x80] != 0x80) return 0;
    return requestWindow + 0xac;
}
