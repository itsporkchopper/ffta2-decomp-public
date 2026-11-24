#include "types.h"

typedef struct {
    u8 pad[0xa];
    u8 selectorMap[11];
    u8 pad15;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 2;
    u8 lastSelector : 4;
} O;

u8 *EfxSequenceResource_UpdateLastSelector(O *descriptor)
{
    s32 i;
    u32 lastSelector;
    if (descriptor->lastSelector == 15) descriptor->b1 = 0;
    i = 0;
    lastSelector = i;
    goto cond;
body:
    if (descriptor->selectorMap[i] != 0) lastSelector = i;
    i++;
cond:
    if (i < 0xb) goto body;
    descriptor->lastSelector = lastSelector;
    return (u8 *)descriptor + 0x6c;
}
