#include "types.h"

typedef struct { s16 x, y; } P;
typedef struct { u8 pad[0x44]; s32 f44; s32 pad48; s32 f4c; } Q;
typedef struct { s16 x, y; s32 pad; } T8;

typedef struct {
    u16 pal[96];
    u16 *c0;
    u16 *c4;
    u16 *c8;
    u16 *cc;
    u16 *d0;
    u32 padd4;
    u8 *d8;
    u8 pad_dc[0xec - 0xdc];
    s32 ec;
    s32 f0;
    u8 pad_f4[0xfc - 0xf4];
    u8 bfc;
    u8 bfd;
    u8 bfe;
    u8 bff;
    s16 mi;
    s16 mi2;
    u8 pad_104[0x110 - 0x104];
    float f110;
    float f114;
    s32 f118;
    s32 f11c;
    s32 f120;
    s32 f124;
    s32 f128;
    s32 f12c;
    s32 f130;
    s32 f134;
    s32 f138;
    u8 pad_13c[0x178 - 0x13c];
    void *f178;
    u8 pad_17c[0x184 - 0x17c];
    void *f184;
    u8 pad_188[0x1c0 - 0x188];
    Q *f1c0;
    Q *a1c4[16];
    Q *a204[16];
    u32 pad244[4];
    Q *a254[32];
    s32 n2d4;
} G;

typedef struct {
    u8 pad[0x378];
    s32 f378;
    u8 pad_37c[0x398 - 0x37c];
    s32 f398;
    s32 f39c;
    T8 t3a0[1];
    u8 pad_3a8[0x87c - 0x3a8];
    void *f87c;
} H;

#define H8(g) ((H *)((u8 *)(g) + 0x8000))

typedef struct {
    u8 pad[0xc];
    void (*fn)(s32);
} Self;

extern G *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];

extern s32 SaveData_GetByteVariable(s32);
extern void WorldMap_ResetCursorToArea(s32, s32);
extern void WorldMap_ClampScrollOffsetToCursor(void);
extern void WorldMap_ClampScrollOffset(void);
extern void WorldMap_ReleaseListedEffects(void);
extern void WorldMap_CreateEffectList(void);
extern void WorldMap_BlendPalette(u16 *, u16 *, u16 *, u32, int);
extern void func_020a3884(void *, u32, void *, u32);
extern u32 WorldMap_StepScrollOffset(s32, s32);
extern void WorldMap_ReleaseEffectSlot(void *);
extern void WorldMap_UnloadArea(void);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void WorldMap_ExitAreaView(Self *self, s32 idx)
{
    s32 mi = gWorldMap->mi;
    P *tp;
    s32 i;
    s32 sx;
    s32 sy;
    s32 sel;
    s32 j;
    s32 ex;

    sx = (s32)(gWorldMap->d8 + 8);
    ex = gWorldMap->ec;
    sel = gWorldMapAreaPointIndices[mi];
    i = gWorldMap->f0;
    tp = &((P *)sx)[sel];
    gWorldMap->f128 = ((P *)sx)[sel].x << 12;
    gWorldMap->f12c = tp->y << 12;
    WorldMap_ResetCursorToArea(SaveData_GetByteVariable(0x16), idx);
    WorldMap_ClampScrollOffsetToCursor();
    WorldMap_ClampScrollOffset();
    sx = gWorldMap->ec;
    sy = gWorldMap->f0;
    gWorldMap->ec = ex;
    gWorldMap->f0 = i;
    gWorldMap->mi = idx;
    WorldMap_ReleaseListedEffects();
    WorldMap_CreateEffectList();
    i = 0;
    goto cond;
body:
    idx = 0x100 - i;
    gWorldMap->f114 = 0.5f + 0.5f * (float)idx / 256.0f;
    gWorldMap->f110 = 1.0f + (float)idx / 256.0f;
    H8(gWorldMap)->f378 = (idx * 31) / 256;
    gWorldMap->f138 = ((idx << 12) / 512) + 0x800;
    gWorldMap->f130 = gWorldMap->f118 + (gWorldMap->f120 << 12);
    gWorldMap->f134 = gWorldMap->f11c + (gWorldMap->f124 << 12);
    gWorldMap->f1c0->f4c = (i * 31) / 256;
    gWorldMap->f1c0->f44 = ((idx << 12) / 256) + 0x1000;
    ((Q *)H8(gWorldMap)->f87c)->f4c = H8(gWorldMap)->f378;
    j = 0;
    goto jc;
jb:
    {
        Q *q = gWorldMap->a1c4[j];
        if (q != 0) {
            q->f44 = gWorldMap->f138;
            q->f4c = H8(gWorldMap)->f378;
        }
        q = gWorldMap->a204[j];
        if (q != 0) {
            q->f44 = gWorldMap->f138;
            q->f4c = H8(gWorldMap)->f378;
        }
    }
    j++;
jc:
    if (j < 0x10) goto jb;
    j = 0;
    goto kc;
kb:
    {
        Q *q = gWorldMap->a254[j];
        j++;
        q->f4c = gWorldMap->f1c0->f4c;
        q->f44 = gWorldMap->f1c0->f44;
    }
kc:
    if (j < gWorldMap->n2d4) goto kb;
    WorldMap_BlendPalette(gWorldMap->c8, gWorldMap->c4, (u16 *)gWorldMap, i, 0x40);
    WorldMap_BlendPalette(gWorldMap->c8, gWorldMap->c0, (u16 *)gWorldMap + 0x20, i, 0x40);
    WorldMap_BlendPalette(gWorldMap->d0, gWorldMap->cc, (u16 *)gWorldMap + 0x40, i, 0x40);
    func_020a3884(gWorldMap->f178, gWorldMap->bfd, gWorldMap, 0x40);
    func_020a3884(gWorldMap->f178, gWorldMap->bfc, (u16 *)gWorldMap + 0x20, 0x40);
    func_020a3884(gWorldMap->f184, gWorldMap->bff, (u16 *)gWorldMap + 0x40, 0x40);
    WorldMap_StepScrollOffset(sx, sy);
    {
        T8 *b = (T8 *)((u8 *)gWorldMap + 0x83a0) + mi;
        gWorldMap->f118 = (((b->x * 2 - tp->x) << 12) - gWorldMap->ec);
        gWorldMap->f11c = (((b->y * 2 - tp->y) << 12) - gWorldMap->f0);
    }
    self->fn(1);
    i += 8;
cond:
    if (i <= 0x100) goto body;
    ((Q *)H8(gWorldMap)->f87c)->f4c = 0;
    H8(gWorldMap)->f398 = -1;
    H8(gWorldMap)->f39c = 0;
    WorldMap_ReleaseEffectSlot(H8(gWorldMap)->f87c);
    H8(gWorldMap)->f87c = 0;
    j = 1;
wl:
    if (WorldMap_StepScrollOffset(sx, sy) != 1) {
        self->fn(j);
        goto wl;
    }
    gWorldMap->mi2 = gWorldMap->mi;
    gWorldMap->f128 = 0;
    gWorldMap->f12c = 0;
    WorldMap_UnloadArea();
}
