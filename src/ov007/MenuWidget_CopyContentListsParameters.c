#include "types.h"
typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 pad85;
    u8 f86;
    u8 f87;
    u16 f88;
    u8 pad2[0x1d7 - 0x8a];
    u8 f1d7;
    u8 pad3[0x1d8 - 0x1d8];
    u32 f1d8;
    u32 f1dc;
    u8 pad4[0x2f0 - 0x1e0];
    u32 f2f0;
    u8 pad5[0x30a - 0x2f4];
    u8 f30a;
    u8 pad6[0x3f8 - 0x30b];
    u32 f3f8;
    u8 pad7[0x404 - 0x3fc];
    u32 f404;
} D;
typedef struct {
    u8 a, b, c, pad3;
    u16 d, pad6;
    u32 e, f;
    u8 g, h, pad12[2];
    u32 i, j, k;
} Sr;
void MenuWidget_CopyContentListsParameters(D *d, Sr *s) {
    d->f84 = s->a;
    d->f86 = s->b;
    d->f87 = s->c;
    d->f88 = s->d;
    d->f1d8 = s->e;
    d->f1dc = s->f;
    d->f1d7 = s->g;
    d->f30a = s->h;
    d->f3f8 = s->j;
    d->f2f0 = s->i;
    d->f404 = s->k;
}
