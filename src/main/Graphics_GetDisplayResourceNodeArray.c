#include "types.h"
void *Graphics_GetDisplayResourceNodeArray(u8 *h)
{
    return h + ((u16 *)h)[1] * 16;
}
