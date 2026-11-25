#include "types.h"

void NameEntry_GetKeyboardGridDimensions(u8 *o, u32 *a, u32 *b)
{
    if (a != 0) *a = o[0x87];
    if (b != 0) *b = o[0x88];
}
