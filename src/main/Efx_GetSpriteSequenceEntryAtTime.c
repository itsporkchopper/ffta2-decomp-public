#include "types.h"

typedef struct { u8 pad[8]; u8 entryKind, duration; u8 pada[2]; s16 jumpEntryIndex; u8 pade[2]; } EfxSpriteSequenceEntry;
typedef struct {
    u8 pad[0x10];
    u16 entryCount, n12, n14;
    u16 fl : 1;
    EfxSpriteSequenceEntry *entries;
} EfxSpriteSequenceResource;

EfxSpriteSequenceEntry *Efx_GetSpriteSequenceEntryAtTime(EfxSpriteSequenceResource *sequenceResource, s32 playbackPosition, s32 endMode) {
    EfxSpriteSequenceEntry *lastFrameEntry = 0;
    s32 entryIndex;
    s32 elapsedDuration;
again:
    elapsedDuration = 0;
    entryIndex = 0;
    goto cond;
body:
    {
        EfxSpriteSequenceEntry *entry = &sequenceResource->entries[entryIndex];
        switch (entry->entryKind) {
        case 0:
            elapsedDuration += entry->duration;
            if (elapsedDuration > playbackPosition) return entry;
            lastFrameEntry = entry;
            break;
        case 1:
            if (entryIndex == entry->jumpEntryIndex) return lastFrameEntry;
            entryIndex = entry->jumpEntryIndex - 1;
            break;
        case 2:
            switch (endMode) {
            case 0: return lastFrameEntry;
            case 1: playbackPosition -= elapsedDuration; goto again;
            case 2: return 0;
            }
            break;
        }
    }
    entryIndex++;
cond:
    if (entryIndex < ((volatile EfxSpriteSequenceResource *)sequenceResource)->entryCount) goto body;
    switch (endMode) {
    case 0: return lastFrameEntry;
    case 1: playbackPosition -= elapsedDuration; goto again;
    case 2: return 0;
    default: return 0;
    }
}
