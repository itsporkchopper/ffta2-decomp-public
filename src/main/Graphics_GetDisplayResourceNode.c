#include "types.h"
extern u8 *Graphics_GetDisplayResourceNodeArray(void *h);
u8 *Graphics_GetDisplayResourceNode(void *nodeResourceAddress, u32 i)
{
    if (i == 0xffff) return 0;
    return Graphics_GetDisplayResourceNodeArray(nodeResourceAddress) + i * 0x3c;
}
