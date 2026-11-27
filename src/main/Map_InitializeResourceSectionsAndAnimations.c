#include "types.h"
typedef struct { u8 p0[1]; u8 b1; u16 h2; u16 h4; u8 p6[6]; u32 fc; } R;
typedef struct { R *r; u8 b4, b5, b6, b7; u16 h8, ha; u32 f : 1; } Ent;
typedef struct { u8 p0[8]; u8 b8; u8 p9[3]; u32 off[1]; } H0;
typedef struct { u8 p0[8]; u16 n; u8 pad[2]; s16 xy[1]; } H1;
typedef struct { s16 x, y, x2, y2; } Bx;
typedef struct { s16 x0, y0, a, b; } Dummy;
typedef struct {
    u8 p0[0x3e]; s16 h3e, h40, h42, h44;
    u8 p46[0x8a];
    u8 *tab[7];
    Ent *fec;
} S;
typedef struct { u8 p0[0x10]; u8 off; u8 n; } D;
extern s32 Map_FindResourceSectionType(void *);
extern void Map_SortLayerQuadsAndRemapAnimations(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Map_InitializeResourceSectionsAndAnimations(S *s0, D *d0)
{
        s32 i;
    D *d;
    S *s;
    u8 *p;
        d = d0;
    s = s0;
    i = 0;
    p = (u8 *)d + d->off;
    goto c1;
b1:
    switch (Map_FindResourceSectionType(p)) {
    case 0: s->tab[0] = p; break;
    case 1: s->tab[1] = p; break;
    case 2: s->tab[2] = p; break;
    case 3: s->tab[3] = p; break;
    case 4: s->tab[4] = p; break;
    case 5: s->tab[5] = p; break;
    case 6: s->tab[6] = p; break;
    }
    i++;
    p += *(u32 *)(p + 4);
c1:
    if (i < d->n) goto b1;
    Map_SortLayerQuadsAndRemapAnimations(s);
    s->h3e = 0x400;
    i = 0;
    s->h42 = i;
    s->h40 = 0x300;
    s->h44 = i;
    if (s->tab[0] != 0) {
        goto c2;
b2:
        {
            Bx *e = (Bx *)(s->tab[0] + 0xc + i * 0x3c);
            i++;
            if (e->x < s->h3e) s->h3e = e->x;
            if (((s16 *)e)[12] > s->h42) s->h42 = ((s16 *)e)[12];
            if (e->y < s->h40) s->h40 = e->y;
            if (((s16 *)e)[13] > s->h44) s->h44 = ((s16 *)e)[13];
        }
c2:
        if (i < *(u16 *)(s->tab[0] + 8)) goto b2;
    }
    if (s->tab[4] != 0) {
        s32 n = *(u8 *)(s->tab[4] + 8);
        Ent *q;
        u8 *t;
        s32 sz = n << 4;
        q = Mem_AllocFromHeap(6, sz >= 0 ? sz : -sz, 5, 1);
        MI_CpuFill8(q, 0, sz);
        i = 0;
        s->fec = q;
        goto c3;
b3:
        t = ((volatile S *)s)->tab[4];
        q->r = (R *)(t + *(u32 *)(t + i * 4 + 0xc));
        q->b4 = 0;
        q->b5 = 0;
        q->b6 = q->r->b1 - 1;
        q->h8 = q->r->h2;
        q->ha = q->r->h4;
        if ((q->r->fc & 1) == 0) q->f = 1;
        i++;
        q++;
c3:
        if (i < *(u8 *)(s->tab[4] + 8)) goto b3;
    }
}
