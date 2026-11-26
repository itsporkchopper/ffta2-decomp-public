#include "types.h"

typedef struct {
    u8 pad0[0x70];
} MenuUnitEntryStrideAccess;

typedef struct {
    u8 pad0[8];
    MenuUnitEntryStrideAccess *entries;
    u8 pad0c[0x145 - 0xc];
    s8 entryCount;
    s8 creationCursor;
    s8 batchSpan;
} MenuUnitCreationBatchAccess;

extern MenuUnitCreationBatchAccess gMenuUnitListRuntimeHeader;
extern void MenuUnitSprite_CreateProjectedAnimation(MenuUnitEntryStrideAccess *);

#pragma opt_strength_reduction off
s32 MenuUnitList_ProcessSpriteCreationBatch(void) {
    MenuUnitCreationBatchAccess *batchState = &gMenuUnitListRuntimeHeader;
    s32 attemptedCreation = 0;
    s32 i;
    if (batchState->creationCursor >= batchState->entryCount) return 0;
    i = batchState->creationCursor;
    goto cond;
body:
    if (i >= batchState->entryCount) goto done;
    MenuUnitSprite_CreateProjectedAnimation(&batchState->entries[i]);
    attemptedCreation = 1;
    i++;
cond:
    if (i < batchState->creationCursor + batchState->batchSpan) goto body;
done:
    batchState->creationCursor += batchState->batchSpan;
    return attemptedCreation;
}
