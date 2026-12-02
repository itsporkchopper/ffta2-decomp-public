#include "types.h"

typedef struct {
    u8 partCount;
    u8 pad[3];
    u32 parts;
} EfxOamSpriteFrameView;

extern void Mem_FreeAny(u32 ptr);

void Efx_ReleaseOamSpriteEntryBuffer(EfxOamSpriteFrameView *frame)
{
    if (frame == 0 || frame->parts == 0) {
        return;
    }
    Mem_FreeAny(frame->parts);
    frame->parts = 0;
    frame->partCount = 0;
}
