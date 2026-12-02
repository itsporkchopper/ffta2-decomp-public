#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroup;
    u32 instance;
    u32 loadRequest;
    u32 resourceFileSize;
    s8 state;
    u8 pad[3];
} EfxMapEntryView;

typedef struct {
    EfxMapEntryView entries[8];
    u8 pad[4];
    u8 loadInProgress;
} EfxMapHandleEntriesView;

extern EfxMapHandleEntriesView gEfxMapHandleEntries;
extern void EfxMap_BeginResourceLoad(EfxMapEntryView *);
extern s32 Efx_PollLoadRequest(u32);
extern void EfxMap_ImportLoadedResource(EfxMapEntryView *);
extern s32 EfxMap_TryFinishLoadRelease(EfxMapEntryView *);

#pragma opt_strength_reduction off
void EfxMap_UpdateLoads(void)
{
    s32 i;
    EfxMapEntryView *entry;
    s32 j;
    s32 k;

    i = 0;
    goto cond;
body:
    if (gEfxMapHandleEntries.entries[i].handle == 0) {
        return;
    }
    entry = &gEfxMapHandleEntries.entries[i];
    switch (entry->state) {
    case 1:
        if (gEfxMapHandleEntries.loadInProgress == 0) {
            EfxMap_BeginResourceLoad(entry);
        }
        break;
    case 2:
        if (Efx_PollLoadRequest(entry->loadRequest) != 0) {
            entry->state = 3;
        }
        break;
    case 3:
        EfxMap_ImportLoadedResource(entry);
        break;
    case 4:
        if (EfxMap_TryFinishLoadRelease(entry) == 1) {
            j = i;
            goto cond2;
        body2:
            k = j;
            j++;
            gEfxMapHandleEntries.entries[k] = gEfxMapHandleEntries.entries[j];
        cond2:
            if (j < 7) goto body2;
            gEfxMapHandleEntries.entries[7].handle = 0;
            i--;
        }
        break;
    }
    i++;
cond:
    if (i < 8) goto body;
}
