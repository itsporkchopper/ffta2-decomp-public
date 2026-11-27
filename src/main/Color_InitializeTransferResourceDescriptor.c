#include "types.h"

typedef struct {
    u32 f0, f4, f8;
    s16 fc;
    s8 fe, ff;
    u16 f10;
    u8 f12;
    u32 f14;
    u32 f18;
    s32 f1c;
    u32 f20;
} S;

extern void Color_ReleaseTransferResourcePayload(S *s);

void Color_InitializeTransferResourceDescriptor(S *s, S *src)
{
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = 0;
    s->fc = *(s16 *)src;
    s->fe = ((s8 *)src)[2];
    s->ff = ((s8 *)src)[3];
    s->f18 = 0;
    s->f1c = -1;
    s->f20 = 0;
    Color_ReleaseTransferResourcePayload(s);
}
