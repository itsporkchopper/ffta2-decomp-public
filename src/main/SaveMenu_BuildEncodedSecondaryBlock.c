#include "types.h"

typedef struct S { u32 f0; u16 h4; s8 b6; u8 pad7; u8 d[0x1600]; } S;

extern s8 Rand_NextU32(u32);
extern void MI_CpuCopy8(u32 a, u8 *b, u32 n);
extern u32 SaveMenu_CalculateBlockChecksum(S *s, u32 n);
extern void SaveMenu_SetEncodingSeed(s32 v);
extern u8 SaveMenu_NextEncodingByte(void);

void SaveMenu_BuildEncodedSecondaryBlock(S *s, u32 src)
{
    u32 i;
    u8 *d;
    s->f0 = 0;
    s->h4 = 2;
    s->b6 = Rand_NextU32(0);
    MI_CpuCopy8(src, s->d, 0x1600);
    s->f0 = SaveMenu_CalculateBlockChecksum(s, 0x1608);
    SaveMenu_SetEncodingSeed(s->b6);
    d = s->d;
    i = 0;
    goto cond;
body:
    d[i] = d[i] + SaveMenu_NextEncodingByte();
    i++;
cond:
    if (i < 0x1600) goto body;
}
