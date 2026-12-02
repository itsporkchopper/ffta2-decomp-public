#include "types.h"

typedef struct EfxSpriteSequenceReleaseView {
    u8 pad[0x10];
    u16 entryCount, totalDuration, n14;
    u16 borrowsPayloadData : 1;
    u32 entries;
} EfxSpriteSequenceReleaseView;
extern void Mem_FreeAny(u32);

void Efx_ClearSpriteSequenceResourcePayload(EfxSpriteSequenceReleaseView *sequenceResource) {
    if (sequenceResource->borrowsPayloadData == 0 && sequenceResource->entries != 0) Mem_FreeAny(sequenceResource->entries);
    sequenceResource->entries = 0;
    sequenceResource->entryCount = 0;
    sequenceResource->totalDuration = 0;
    sequenceResource->n14 = 0;
    sequenceResource->borrowsPayloadData = 0;
}
