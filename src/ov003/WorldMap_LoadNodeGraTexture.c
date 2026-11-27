#include "types.h"
#pragma opt_strength_reduction off

typedef struct G {
    u8 pad0[0xe0];
    u8 *fe0;
    u8 pad1[0x836c - 0xe4];
    void *f836c;
    u8 *f8370;
    u8 b8374;
} G;
typedef struct Self {
    void *pad[3];
    void (*wait)(s32);
} Self;
typedef struct Ent {
    u8 pad0[4]; s8 b4; u8 pad5[3];
    s32 f8;
    u8 padc[4];
    s8 data[0x800];
} Ent;
typedef struct Hd {
    u16 h0, h2, h4;
    u8 b6, b7;
} Hd;

extern G *gWorldMap;
extern u8 gWorldMapNodeGraTextureKey[];
extern void MI_CpuFill8(void *, u32, u32);
extern void *UiTexture_CreateFromPixelBuffer(void *, void *, void *, s32);
extern u32 UiTexture_AddPaletteFromMemory(void *, void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiTexture_QueuePixelUpload(void *, void *);
extern void UiTexture_QueuePaletteSlotUpload(void *, void *, s32, u32);
extern s32 UiTexture_PollTransfers(void *, s32);

void WorldMap_LoadNodeGraTexture(s32 idx, Self *self)
{
    Hd s;
    G *g;
    Ent *e;
    s32 off;
    s32 j, i, k;
    s32 one;
    void *h;
    u32 r;
    s8 *src;

    g = gWorldMap;
    e = (Ent *)(g->fe0 + idx * 0x810);
    s.h0 = 0;
    s.h2 = 0x20;
    s.h4 = 0x30;
    s.b6 = e->b4;
    src = e->data;
    s.b7 = 1;
    off = e->f8;
    MI_CpuFill8(g->f8370, 0, 0x600);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    k = j + i * 0x20;
    gWorldMap->f8370[k] = src[k];
    j++;
c2:
    if (j < 0x20) goto b2;
    i++;
c1:
    if (i < s.h4) goto b1;
    if (gWorldMap->f836c == 0) {
        h = UiTexture_CreateFromPixelBuffer(&s, gWorldMap->f8370, gWorldMapNodeGraTextureKey, 3);
        r = UiTexture_AddPaletteFromMemory(h, src + off, 0x200) & 0xff;
        one = 1;
        for (;;) {
            if (UiResource_AreLoadsComplete() != 0) break;
            self->wait(one);
        }
        gWorldMap->f836c = h;
        gWorldMap->b8374 = r;
        return;
    }
    UiTexture_QueuePixelUpload(gWorldMap->f836c, gWorldMap->f8370);
    UiTexture_QueuePaletteSlotUpload(gWorldMap->f836c, src + off, 0x200, gWorldMap->b8374);
    one = 1;
    j = 0;
    for (;;) {
        if (UiTexture_PollTransfers(gWorldMap->f836c, j) != 0) break;
        self->wait(one);
    }
}
