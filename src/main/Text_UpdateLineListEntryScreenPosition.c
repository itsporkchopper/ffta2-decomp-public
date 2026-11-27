#include "types.h"

typedef struct {
    u8 pad0[0x14];
    s16 h14;
    s16 h16;
    u8 pad18[0x14];
    u8 b2c;
    u8 pad2d;
    u16 h2e;
    u8 pad30[6];
    u16 h36;
} E;

typedef struct {
    u8 pad[0x1c];
    E *f1c;
} B;

typedef struct {
    u32 lo : 14;
    u32 mode : 2;
    u32 hi : 16;
    u8 pad4[0x14];
    s16 h18;
} Y;

typedef struct {
    u32 f0;
    Y *f4;
    B *f8;
    u8 padc[8];
    s32 f14;
    u16 h18;
} C;

typedef struct {
    u8 pad[0x24];
    s32 f24;
    s32 f28;
} A;

extern void Map_GetViewPosition(s16 *a, s16 *b);

void Text_UpdateLineListEntryScreenPosition(A *a, u32 b, C *c)
{
    s16 x;
    s16 y;
    B *w;
    if (((u32 *)b)[3] == 0 || c->f8 == 0) return;
    Map_GetViewPosition(&x, &y);
    w = c->f8;
    w->f1c->b2c = c->f14;
    w->f1c->h2e = c->h18;
    w->f1c->h14 = a->f24 - x;
    w->f1c->h16 = a->f28 - y;
    switch (c->f4->mode) {
    case 1:
        w->f1c->h14 = w->f1c->h14 + (c->f4->h18 >> 1);
        w->f1c->h14 = w->f1c->h14 - (w->f1c->h36 >> 1);
        break;
    case 2:
        w->f1c->h14 = w->f1c->h14 + (w->f1c->h36 >> 1);
        break;
    }
}
