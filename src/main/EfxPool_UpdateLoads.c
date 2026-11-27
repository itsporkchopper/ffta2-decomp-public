#include "types.h"

typedef struct EfxPoolLoadEntryView {
    u32 handle;
    u32 resourceGroup;
    u32 instanceAddress;
    u32 loadRequestIndex;
    u32 resourceByteCount;
    u8 resourceIdLowByte;
    u8 resourceIdHighByte;
    u8 state : 4;
    u8 hi16 : 4;
    u8 b17;
    struct EfxPoolLoadEntryView *next;
    struct EfxPoolLoadEntryView *prev;
    u8 sequenceResourceIndex;
    u8 pad21[3];
    u32 resourceKind;
} EfxPoolLoadEntryView;

typedef struct {
    EfxPoolLoadEntryView entries[16];
    EfxPoolLoadEntryView *activeHead;
    EfxPoolLoadEntryView *activeTail;
    EfxPoolLoadEntryView *freeHead;
    u32 handleGenerationCounter;
    u8 resourceLoadActive;
} EfxPoolLoadStatePrefixView;

typedef struct {
    u8 pad[0xe4];
    u8 mapResourceLoadActive;
} EfxMapLoadGatePrefixView;

extern EfxPoolLoadStatePrefixView gEfxPoolEntryAndLoadStatePrefix;
extern EfxMapLoadGatePrefixView gEfxMapHandleEntries;
extern s32 Efx_PollLoadRequest(u32);
extern u32 Efx_GetLoadSize(u32);
extern s32 GraphicsTransferQueue_HasNoPendingTransfersOrFrees(void);
extern s32 EfxPool_PollSoundArchiveLoads(EfxPoolLoadEntryView *);
extern void EfxPool_BeginResourceLoad(EfxPoolLoadEntryView *);
extern void EfxPool_ImportLoadedResource(EfxPoolLoadEntryView *);
extern u32 EfxPool_TryCompleteLoadCancellation(EfxPoolLoadEntryView *);

void EfxPool_UpdateLoads(void)
{
    EfxPoolLoadEntryView *entry;
    EfxPoolLoadEntryView *nextEntry;

    entry = gEfxPoolEntryAndLoadStatePrefix.activeHead;
    goto cond;
body:
    {
        nextEntry = entry->next;
        switch (entry->state) {
        case 1:
            if (gEfxMapHandleEntries.mapResourceLoadActive == 0 && gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive == 0) {
                EfxPool_BeginResourceLoad(entry);
            }
            break;
        case 2:
            if (Efx_PollLoadRequest(entry->loadRequestIndex) != 0) {
                entry->resourceByteCount = Efx_GetLoadSize(entry->loadRequestIndex);
                if (entry->resourceByteCount == 0xc60) {
                    entry->sequenceResourceIndex = 1;
                }
                entry->state = 3;
            }
            break;
        case 3:
            EfxPool_ImportLoadedResource(entry);
            break;
        case 4:
            EfxPool_TryCompleteLoadCancellation(entry);
            break;
        case 8:
            if (GraphicsTransferQueue_HasNoPendingTransfersOrFrees() != 0) {
                if (EfxPool_PollSoundArchiveLoads(entry) != 0) {
                    entry->state = 5;
                    gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
                }
            }
            break;
        }
        entry = nextEntry;
    }
cond:
    if (entry != 0) goto body;
}
