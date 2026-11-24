#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    u16 id;
    u16 x;
    u32 w;
} Ent;
typedef struct {
    u16 a;
    u16 b;
    u8 pad[6];
    s16 cnt;
    Ent e[1];
} Hdr;
typedef struct {
    u32 f0;
    s32 f4;
    u32 f8;
    u32 fc;
} Top;

extern u8 gAudioStreamFile[];
extern Top gAudioStreamFileHeader;
extern Hdr *gAudioStreamHeader;
extern s32 gAudioStreamRemainingBytes;
extern s32 gAudioStreamCompressedChunkSize;
extern s32 gAudioStreamLoopStartSample;
extern s32 gAudioStreamLoopEndSample;

extern void FS_ReadFile(u8 *o, void *p, s32 n);

void AudioStream_ReadHeader(void)
{
    s32 i;
    s32 f0;
    s32 f1;
    u32 id;
    Hdr *h;
    s32 t, t2;
    FS_ReadFile(gAudioStreamFile, &gAudioStreamFileHeader, 0x10);
    FS_ReadFile(gAudioStreamFile, gAudioStreamHeader, 0xc);
    FS_ReadFile(gAudioStreamFile, &gAudioStreamHeader->e[0], gAudioStreamHeader->cnt * 8);
    h = gAudioStreamHeader;
    t = gAudioStreamFileHeader.f4 - 0x10;
    t2 = t - 0x14;
    gAudioStreamRemainingBytes = t2 - ((h->cnt - 1) << 3);
    if (gAudioStreamFileHeader.f8 == 0x20414d49) {
        gAudioStreamCompressedChunkSize = 0x400;
    }
    f0 = f1 = -1;
    i = 0;
    goto cond;
body:
    {
        u8 *wp = (u8 *)h + 0x10;
        *(u32 *)(wp + i * 8) = *(u32 *)(wp + i * 8) << 1;
    }
    h = gAudioStreamHeader;
    id = h->e[i].id;
    if (h->a == id) {
        f0 = i;
    }
    if (h->b == id) {
        f1 = i;
    }
    i++;
cond:
    if (i < h->cnt) goto body;
    gAudioStreamLoopStartSample = 0;
    gAudioStreamLoopEndSample = 0x7ffffffe;
    if (f0 >= 0) {
        gAudioStreamLoopStartSample = (s32)(h->e[f0].w & ~0x80000001) / 2;
    }
    if (f1 >= 0) {
        gAudioStreamLoopEndSample = (s32)(h->e[f1].w & ~0x80000001) / 2;
    }
}
