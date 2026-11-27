#include "types.h"

u32 UiWindow_GetRequestChoiceIndex(u8 *o)
{
    if (o == 0) return 0;
    if (o[0x80] != 0x81) return 0;
    return *(u16 *)(o + 0xfa);
}
