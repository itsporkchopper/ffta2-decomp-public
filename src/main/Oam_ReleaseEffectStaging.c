#include "types.h"

typedef struct {
    u32 f0;
    u32 f4[2];
    u32 pad;
    u32 f10;
} G;

extern G *gOamEffectStagingPointerStorage;
extern void Mem_FreeThunk(u32 a);

void Oam_ReleaseEffectStaging(void)
{
    u8 i;
    if (gOamEffectStagingPointerStorage == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (gOamEffectStagingPointerStorage->f4[i] != 0) {
        Mem_FreeThunk(gOamEffectStagingPointerStorage->f4[i]);
    }
    i = i + 1;
cond:
    if (i < 2) goto body;
    if (gOamEffectStagingPointerStorage->f10 != 0) {
        Mem_FreeThunk(gOamEffectStagingPointerStorage->f10);
    }
    Mem_FreeThunk((u32)gOamEffectStagingPointerStorage);
    gOamEffectStagingPointerStorage = 0;
}
