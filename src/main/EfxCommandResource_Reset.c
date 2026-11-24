#include "types.h"
typedef struct { u8 commandIndex, b, c, entryCount; u32 pad[4]; u8 *entries[16]; } S;
extern void EfxCommandResource_ReleaseEntry(S *, s32);
void EfxCommandResource_Reset(S *resource, s32 commandIndex) {
    s32 z;
    s32 i, entryCount;
    resource->entryCount = 0x10;
    entryCount = resource->entryCount;
    if (entryCount == 0) entryCount = 0x10;
    i = 0;
    z = i;
    goto cond;
body:
    if (resource->entries[i] != 0) {
        EfxCommandResource_ReleaseEntry(resource, *resource->entries[i]);
        resource->entries[i] = (u8 *)z;
    }
    i++;
cond:
    if (i < entryCount) goto body;
    resource->commandIndex = commandIndex;
    resource->b = 0;
    resource->c = 0;
}
