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
extern Top data_021277c0;
extern Hdr *gAudioStreamHeader;
extern s32 data_021277bc;
extern s32 data_021277d4;
extern s32 data_021277dc;
extern s32 data_021277d8;

extern void FS_ReadFile(u8 *o, void *p, s32 n);

void AudioStream_ReadHeader(void)
{
    s32 i;
    s32 f0;
    s32 f1;
    u32 id;
    Hdr *h;
    s32 t, t2;
    FS_ReadFile(gAudioStreamFile, &data_021277c0, 0x10);
    FS_ReadFile(gAudioStreamFile, gAudioStreamHeader, 0xc);
    FS_ReadFile(gAudioStreamFile, &gAudioStreamHeader->e[0], gAudioStreamHeader->cnt * 8);
    h = gAudioStreamHeader;
    t = data_021277c0.f4 - 0x10;
    t2 = t - 0x14;
    data_021277bc = t2 - ((h->cnt - 1) << 3);
    if (data_021277c0.f8 == 0x20414d49) {
        data_021277d4 = 0x400;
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
    data_021277dc = 0;
    data_021277d8 = 0x7ffffffe;
    if (f0 >= 0) {
        data_021277dc = (s32)(h->e[f0].w & ~0x80000001) / 2;
    }
    if (f1 >= 0) {
        data_021277d8 = (s32)(h->e[f1].w & ~0x80000001) / 2;
    }
}
