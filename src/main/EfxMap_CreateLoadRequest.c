#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 a : 6;
    u32 id : 22;
    u32 type : 4;
    u32 resourceId;
    u32 resourceGroup;
    u8 pad_c[0xc];
    u8 state;
} EfxMapEntryView;

extern struct { EfxMapEntryView slots[8]; u32 handleCounter; u8 e4; } gEfxMapHandleEntries;
extern EfxMapEntryView *EfxMap_FindFreeHandleEntry(void);
struct EfxMapEntryView;
extern u32 EfxMap_FindSharedResourceGroup(u32 resourceId, struct EfxMapEntryView *excludedEntry);
extern s32 EfxMap_BeginResourceLoad(EfxMapEntryView *);

u32 EfxMap_CreateLoadRequest(u32 resourceId)
{
    EfxMapEntryView *entry;
    u32 z;

    entry = EfxMap_FindFreeHandleEntry();
    if (entry == 0) goto ret0;
    z = 0;
    gEfxMapHandleEntries.handleCounter++;
    entry->type = 3;
    entry->id = (u16)gEfxMapHandleEntries.handleCounter;
    entry->a = 0;
    entry->resourceId = resourceId;
    entry->resourceGroup = z;
    entry->state = z;
    entry->resourceGroup = EfxMap_FindSharedResourceGroup(resourceId, 0);
    if (entry->resourceGroup != 0) {
        entry->state = 5;
    } else {
        if (EfxMap_BeginResourceLoad(entry) == 0) {
            *(u32 *)entry = 0;
            entry->state = 0;
            goto ret0;
        }
    }
    return *(u32 *)entry;
ret0:
    return 0;
}
