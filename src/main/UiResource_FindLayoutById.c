#include "types.h"
typedef struct { u16 offset; u16 layoutId; } UiLayoutLookupEntry;
typedef struct { u8 pad[4]; u16 layoutCount; UiLayoutLookupEntry p[1]; } UiResourceLayoutLookupAccess;
u8 *UiResource_FindLayoutById(UiResourceLayoutLookupAccess *resource, u32 layoutId) {
    UiLayoutLookupEntry *entry;
    s32 i;
    u32 entryId;
    u32 offset;
    i = 0;
    entry = resource->p;
    goto cond;
body:
    offset = entry->offset;
    entryId = entry->layoutId;
    entry++;
    if (entryId == layoutId) {
        return (u8 *)resource + offset;
    }
    i++;
cond:
    if (i < ((volatile UiResourceLayoutLookupAccess *)resource)->layoutCount) goto body;
    return 0;
}
