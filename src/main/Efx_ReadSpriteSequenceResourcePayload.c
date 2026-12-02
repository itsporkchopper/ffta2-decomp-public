#include "types.h"

typedef struct { u8 pad[8]; u8 entryKind, duration; u8 padb[6]; } EfxSpriteSequenceEntry;
typedef struct EfxSpriteSequenceResource {
    u8 pad[0x10];
    u16 entryCount, totalDuration, n14;
    u16 borrowsPayloadData : 1;
    EfxSpriteSequenceEntry *entries;
} EfxSpriteSequenceResource;
extern void Efx_ClearSpriteSequenceResourcePayload(EfxSpriteSequenceResource *);
extern void MI_CpuCopy8(void *, void *, u32);
extern void *Mem_AllocByCategory(u32, u32);

#pragma opt_strength_reduction off
u8 *Efx_ReadSpriteSequenceResourcePayload(EfxSpriteSequenceResource *sequenceResource, u8 *payloadCursor) {
    u32 entryTableByteCount;
    s32 i;
    Efx_ClearSpriteSequenceResourcePayload(sequenceResource);
    MI_CpuCopy8(payloadCursor, &sequenceResource->entryCount, 2);
    payloadCursor += 2;
    entryTableByteCount = sequenceResource->entryCount << 4;
    if (sequenceResource->borrowsPayloadData != 0) {
        sequenceResource->entries = (EfxSpriteSequenceEntry *)payloadCursor;
        payloadCursor += entryTableByteCount;
    } else {
        sequenceResource->entries = Mem_AllocByCategory(entryTableByteCount, 0);
        MI_CpuCopy8(payloadCursor, sequenceResource->entries, entryTableByteCount);
        payloadCursor += entryTableByteCount;
    }
    i = 0;
    goto cond;
body:
    {
        EfxSpriteSequenceEntry *entry = &sequenceResource->entries[i];
        if (entry->entryKind == 0) {
            sequenceResource->totalDuration += entry->duration;
            if (i < 0x20) sequenceResource->n14 += entry->duration;
        }
    }
    i++;
cond:
    if (i < sequenceResource->entryCount) goto body;
    return payloadCursor;
}
