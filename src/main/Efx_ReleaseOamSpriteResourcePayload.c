#include "types.h"

typedef struct {
    u32 pad[4];
    u8 f10;
    u8 pad1[3];
    u8 *f14;
    u32 f18;
    u32 f1c;
    s32 f20;
} S;

extern void Efx_ReleaseOamSpriteEntryBuffer(u8 *e);
extern void Mem_FreeAny(u8 *p);
extern void Mem_FreeThunk(u32 p);
extern void Heap_FreeById(s32 a, s32 *b);

#pragma opt_strength_reduction off
void Efx_ReleaseOamSpriteResourcePayload(S *s)
{
    if (s->f14 != 0) {
        s32 i = 0;
        goto cond;
    body:
        Efx_ReleaseOamSpriteEntryBuffer(s->f14 + i * 8);
        i++;
    cond:
        if (i < s->f10) goto body;
        Mem_FreeAny(s->f14);
        s->f14 = 0;
    }
    s->f10 = 0;
    if (s->f1c != 0) {
        Mem_FreeThunk(s->f1c);
        s->f1c = 0;
    }
    s->f18 = 0;
    if (s->f20 != -1) {
        Heap_FreeById(4, &s->f20);
    }
}
