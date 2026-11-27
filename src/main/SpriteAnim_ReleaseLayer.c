#include "types.h"

extern u32 SpriteAnim_GetLayerResourceIds(void *e, s32 i, u16 *a, u16 *b);
extern u8 *List_FindByKey(void *l, u32 k);
extern void SpriteResource_ReleaseAnimation(void *c, u32 v);
extern void SpriteResource_FreeGraphicsRequests(void *p);
extern void *List_Remove(void *l, void *n);
extern void FileEntry_Close(void *p);
extern void Mem_Free(void *p);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern void SpriteAnim_FreeTextureRange(void *g, u32 v);
extern void SpriteAnim_FreePaletteRange(void *g, u32 v);

typedef void (*Fn)(u32);

typedef struct {
    u8 pad[0x3dc0];
    void *f3dc0;
    u8 pad2[0x3dd0 - 0x3dc4];
    void *f3dd0;
} C;

typedef struct {
    u8 pad[0x5fa0];
    C *fa0;
} G;

typedef struct {
    u8 pad[0x10];
    u32 f10[8];
    u8 pad2[0x140 - 0x30];
    s16 f140;
    u8 pad3[0x144 - 0x142];
    u32 f144;
} E;

typedef struct {
    u8 pad[8];
    s32 f8;
    u8 pad2[0x14 - 0xc];
    void *f14;
    void *f18;
    u16 a[0x20];
    s16 f5c;
    u8 pad3[2];
    void *f60;
} R;

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void SpriteAnim_ReleaseLayer(G *g, E *e, s32 idx)
{
    u32 i;
    u32 v;
    u16 x, y;
    u32 key;
    R *r;
    s32 m, n;
    u8 *p;
    u8 *p44;
    u32 off;
    u8 *q;
    u8 *t;
    u8 *p50;

    i = 0;
    goto oc;
ob:
    v = *(u32 *)((u8 *)e + i * 16 + idx * 4 + 0x10);
    if (v == 0xffffffff) goto onext;
    if (v != 0) goto rel;
    SpriteAnim_GetLayerResourceIds(e, idx, &x, &y);
    if (idx > 0 && (e->f144 & 0x20000000)) {
        key = ((y << 8) | ((i & 3) << 4) | 1) | (x << 16);
    } else {
        key = (idx | ((y << 8) | ((i & 3) << 4))) | (x << 16);
    }
    *(u32 *)((u8 *)e + i * 16 + idx * 4 + 0x10) = (u32)List_FindByKey(g->fa0->f3dc0, key);
    v = *(u32 *)((u8 *)e + i * 16 + idx * 4 + 0x10);
    if (v != 0) goto rel;
    r = (R *)List_FindByKey(g->fa0->f3dd0, x);
    if (r == 0) goto onext;
    r->f8 = r->f8 - 1;
    if (r->f8 > 0) goto more;
    SpriteResource_FreeGraphicsRequests(r->f18);
    g->fa0->f3dd0 = List_Remove(g->fa0->f3dd0, r);
    if (r->f14 != 0) {
        FileEntry_Close(r->f14);
    }
    Mem_Free(r);
    goto onext;
more:
    m = 0;
    goto mc;
mb:
    if (*(u16 *)((u8 *)e + 0x14a) == r->a[m]) {
        MI_CpuCopy8(&r->a[m + 1], &r->a[m], (n - m - 1) * 2);
        r->f5c = r->f5c - 1;
        goto onext;
    }
    p = List_FindByKey(r->f60, x);
    if (p != 0) {
        SpriteResource_ReleaseAnimation(g->fa0, (u32)p);
    }
    m++;
mc:
    n = r->f5c;
    if (m < n) goto mb;
    p = 0;
    goto onext;
rel:
    SpriteResource_ReleaseAnimation(g->fa0, v);
onext:
    i++;
oc:
    if (i <= 1) goto ob;
    if (e->f140 <= idx) return;
    p44 = (u8 *)e + 0x44;
    off = idx * 0x44;
    q = (u8 *)e + off;
    *(u16 *)(q + 0x5c) = 0xffff;
    if (*(u32 *)(p44 + off) != 0) {
        if ((e->f144 & 0x100000) == 0) {
            (*(Fn *)((u8 *)g + 0x5fc0))(*(u32 *)(q + 0x40));
        } else {
            SpriteAnim_FreeTextureRange(g, *(u32 *)(q + 0x40));
        }
        *(u32 *)(p44 + off) = 0;
    }
    p50 = (u8 *)e + 0x50;
    if (*(u32 *)(p50 + off) == 0) return;
    if ((e->f144 & 0x100000) == 0) {
        (*(Fn *)((u8 *)g + 0x5fc4))(*(u32 *)((u8 *)e + off + 0x4c));
    } else {
        SpriteAnim_FreePaletteRange(g, *(u32 *)((u8 *)e + off + 0x4c));
    }
    *(u32 *)(p50 + off) = 0;
}
