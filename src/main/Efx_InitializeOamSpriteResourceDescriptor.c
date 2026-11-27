#include "types.h"

typedef struct {
    u32 f0, f4, f8;
    s16 fc;
    s8 fe, ff;
    u8 f10;
    u8 pad[3];
    u32 f14;
    u32 f18;
    u32 f1c;
    s32 f20;
} S;

extern void Efx_ReleaseOamSpriteResourcePayload(S *s);

void Efx_InitializeOamSpriteResourceDescriptor(S *s, S *src)
{
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = 0;
    s->fc = *(s16 *)src;
    s->fe = ((s8 *)src)[2];
    s->ff = ((s8 *)src)[3];
    s->f14 = 0;
    s->f1c = 0;
    s->f20 = -1;
    Efx_ReleaseOamSpriteResourcePayload(s);
}
