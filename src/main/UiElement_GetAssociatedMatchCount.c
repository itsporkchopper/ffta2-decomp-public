#include "types.h"
u8 UiElement_GetAssociatedMatchCount(u8 *element)
{
    return element[0x1d];
}
