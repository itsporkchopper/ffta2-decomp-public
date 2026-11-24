#include "types.h"
extern u32 SpriteFrame_GetLayoutDataSize(void *);
u32 SpriteFrame_GetRuntimeSize(void *resource)
{
    return SpriteFrame_GetLayoutDataSize(resource) + 0xc;
}
