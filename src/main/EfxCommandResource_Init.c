#include "types.h"
typedef struct { u8 commandIndex, b, c, entryCount; u32 pad[4]; u32 entries[16]; } S;
void EfxCommandResource_Init(S *resource) {
    s32 i, entryCount;
    resource->commandIndex = 0;
    resource->b = 0;
    resource->c = 0;
    resource->entryCount = 0x10;
    entryCount = resource->entryCount;
    if (entryCount == 0) entryCount = 0x10;
    i = 0;
    goto cond;
body:
    resource->entries[i] = 0;
    i++;
cond:
    if (i < entryCount) goto body;
}
