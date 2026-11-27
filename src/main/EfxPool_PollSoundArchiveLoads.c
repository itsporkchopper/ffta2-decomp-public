#include "types.h"

typedef struct {
    u8 t;
    u8 pad1[0x11];
    char name[1];
    u8 pad13[0x17];
    u8 f2a;
    u8 pad2b;
    u32 f2c;
    u32 pad30[1];
} D;

typedef struct {
    u8 pad0;
    u8 k;
    u8 pad2[0xe];
    u8 n;
    u8 pad11[3];
    D d[1];
} C;

typedef struct {
    u8 pad0[3];
    u8 n;
    u8 pad4[0x10];
    C *c[1];
} B;

typedef struct {
    u8 pad0[0x2c];
    B *b[16];
} A;

typedef struct {
    u8 pad0[0x20];
    A *a[0x80];
} P;

typedef struct {
    u32 pad0;
    P *p;
} S;

extern char gEfxPoolSumnArchivePollingExclusionMarker[];
extern char gEfxPoolCommonArchivePollingExclusionMarker[];
extern s32 strstr(char *, char *);
extern s32 SndPlayer_FinishArchiveLoad(u32);

#pragma opt_strength_reduction off
u32 EfxPool_PollSoundArchiveLoads(S *s)
{
    u32 i;
    u32 j;
    A *a;
    B *b;
    u32 k;
    D *base;
    u32 m;
    C *c;
    D *d;

    i = 0;
    goto ci;
bi:
    a = s->p->a[i];
    if (a == 0) goto ni;
    j = 0;
    goto cj;
bj:
    b = a->b[j];
    if (b == 0) goto nj;
    k = 0;
    goto ck;
bk:
    c = b->c[k];
    if (c == 0 || c->k != 2) goto nk;
    m = 0;
    base = c->d;
    goto cm;
bm:
    d = &base[m];
    if (d->t != 5) goto nm;
    if (strstr(d->name, gEfxPoolCommonArchivePollingExclusionMarker) != 0) goto nm;
    if (strstr(d->name, gEfxPoolSumnArchivePollingExclusionMarker) != 0) goto nm;
    if (d->f2c != 0 && d->f2a != 0) {
        if (SndPlayer_FinishArchiveLoad(d->f2c) == 0) {
            return 0;
        }
    }
nm:
    m++;
cm:
    if (m < c->n) goto bm;
nk:
    k++;
ck:
    if (k < b->n) goto bk;
nj:
    j++;
cj:
    if (j < 16) goto bj;
ni:
    i++;
ci:
    if (i < 0x80) goto bi;
    return 1;
}
