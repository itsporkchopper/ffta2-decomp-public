#include "types.h"
#include "efx_element.h"
typedef struct { u8 pad[8]; u8 entryKind, duration; u8 pada[2]; s16 jumpEntryIndex; u8 pade[2]; } EfxSpriteSequenceEntry;
typedef struct {
    u8 pad[0x10];
    u16 entryCount, n12, n14;
    u16 fl : 1;
    EfxSpriteSequenceEntry *entries;
} EfxSpriteSequenceResource;

EfxSpriteSequenceEntry *Efx_GetSpriteSequenceEntryForPlaybackState(EfxSpriteSequenceResource *sequenceResource, EfxSpritePlaybackState *playbackState) {
    s32 lastFrameEntryIndex;
    s32 entryIndex;
    s32 elapsedDuration;
    s32 entryProgress;
    entryIndex = playbackState->entryIndex;
    entryProgress = playbackState->entryProgress;
    lastFrameEntryIndex = playbackState->lastFrameEntryIndex;
again:
    elapsedDuration = 0;
    goto cond;
body:
    {
        EfxSpriteSequenceEntry *entry = &sequenceResource->entries[entryIndex];
        switch (entry->entryKind) {
        case 0: {
            s32 entryEndTime = elapsedDuration + entry->duration;
            if (entryEndTime > entryProgress) {
                playbackState->entryIndex = entryIndex;
                playbackState->entryProgress = entryProgress - elapsedDuration;
                playbackState->lastFrameEntryIndex = lastFrameEntryIndex;
                return entry;
            }
            elapsedDuration = entryEndTime;
            lastFrameEntryIndex = entryIndex;
            break;
        }
        case 1:
            if (entryIndex == entry->jumpEntryIndex) {
                playbackState->entryIndex = entryIndex;
                playbackState->lastFrameEntryIndex = lastFrameEntryIndex;
                return &sequenceResource->entries[lastFrameEntryIndex];
            }
            entryIndex = entry->jumpEntryIndex - 1;
            break;
        case 2:
            switch (playbackState->endMode) {
            case 0:
                playbackState->entryIndex = entryIndex;
                playbackState->lastFrameEntryIndex = lastFrameEntryIndex;
                return &sequenceResource->entries[lastFrameEntryIndex];
            case 1:
                entryProgress -= elapsedDuration;
                entryIndex = 0;
                goto again;
            case 2:
                return 0;
            }
            break;
        }
    }
    entryIndex++;
cond:
    if (entryIndex < ((volatile EfxSpriteSequenceResource *)sequenceResource)->entryCount) goto body;
    switch (playbackState->endMode) {
    case 0:
        playbackState->entryIndex = entryIndex;
        playbackState->lastFrameEntryIndex = lastFrameEntryIndex;
        return &sequenceResource->entries[lastFrameEntryIndex];
    case 1:
        entryProgress -= elapsedDuration;
        entryIndex = 0;
        goto again;
    case 2:
        return 0;
    default:
        return 0;
    }
}
