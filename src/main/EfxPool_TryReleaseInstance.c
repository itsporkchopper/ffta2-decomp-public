#pragma optimization_level 3
#include "types.h"

typedef struct EfxPoolInstanceReleasePrefixView {
    u8 pad[0x1ef];
    u8 attachmentCount;
    u8 pad2;
    u8 b1f1;
    u8 pad3[2];
    u8 releaseDeferralCallsRemaining;
} EfxPoolInstanceReleasePrefixView;

struct EfxPoolReleaseResourceGroup;

typedef struct EfxPoolReleaseEntryView {
    u32 handle;
    struct EfxPoolReleaseResourceGroup *resourceGroup;
    EfxPoolInstanceReleasePrefixView *instance;
    u32 pad[2];
    u16 resourceId;
    u8 b16;
    u8 b17;
    struct EfxPoolReleaseEntryView *next;
    struct EfxPoolReleaseEntryView *prev;
    u32 pad2[2];
} EfxPoolReleaseEntryView;

typedef struct {
    EfxPoolReleaseEntryView entries[16];
    EfxPoolReleaseEntryView *activeHead;
    EfxPoolReleaseEntryView *activeTail;
    EfxPoolReleaseEntryView *freeHead;
} EfxPoolReleaseStatePrefixView;

extern EfxPoolReleaseStatePrefixView gEfxPoolEntryAndLoadStatePrefix;
extern void Efx_ReleaseResourceGroup(struct EfxPoolReleaseResourceGroup *);

u32 EfxPool_TryReleaseInstance(EfxPoolInstanceReleasePrefixView *instance)
{
    EfxPoolReleaseEntryView *entry;
    EfxPoolReleaseEntryView *nextEntry;

    if (instance->releaseDeferralCallsRemaining != 0) {
        instance->releaseDeferralCallsRemaining = instance->releaseDeferralCallsRemaining - 1;
        return 0;
    }
    entry = gEfxPoolEntryAndLoadStatePrefix.activeHead;
    goto cond;
body:
    nextEntry = entry->next;
    if (entry->instance == instance) {
        if (instance->b1f1 != instance->attachmentCount) {
            goto lc;
lb:
            instance->b1f1++;
lc:
            if (instance->b1f1 != instance->attachmentCount) goto lb;
        }
        Efx_ReleaseResourceGroup(entry->resourceGroup);
        if (entry->prev != 0) {
            entry->prev->next = entry->next;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.activeHead = entry->next;
        }
        if (entry->next != 0) {
            entry->next->prev = entry->prev;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.activeTail = entry->prev;
        }
        entry->prev = 0;
        entry->next = gEfxPoolEntryAndLoadStatePrefix.freeHead;
        if (gEfxPoolEntryAndLoadStatePrefix.freeHead != 0) {
            gEfxPoolEntryAndLoadStatePrefix.freeHead->prev = entry;
        }
        entry->handle &= 0xf000003f;
        entry->instance = 0;
        gEfxPoolEntryAndLoadStatePrefix.freeHead = entry;
    }
    entry = nextEntry;
cond:
    if (entry != 0) goto body;
    return 1;
}
