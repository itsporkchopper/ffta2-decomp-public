#include "efx_sequence_resource.h"

u8 *EfxSequenceResource_UpdateLastSelector(EfxSequenceResourceDescriptor *descriptor, s32 unused)
{
    s32 i;
    u32 lastSelector;
    if (descriptor->header.lastSelector == 15) descriptor->header.useAttachmentIntervalEndTick = 0;
    i = 0;
    lastSelector = i;
    goto cond;
body:
    if (descriptor->header.selectorMap[i] != 0) lastSelector = i;
    i++;
cond:
    if (i < 0xb) goto body;
    descriptor->header.lastSelector = lastSelector;
    return (u8 *)(descriptor + 1);
}
