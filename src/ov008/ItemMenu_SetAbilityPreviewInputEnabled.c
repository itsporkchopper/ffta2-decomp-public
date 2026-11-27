#include "types.h"

typedef struct {
    u8 pad[0xc4];
    u32 : 5;
    u32 f : 1;
} Y;

typedef struct {
    u8 pad[0x7c];
    Y *f7c;
    u8 pad2[0x1d7 - 0x80];
    u8 f1d7;
} Z;

typedef struct {
    u8 pad[0x10];
    Z *f10;
} G;

extern G *gItemMenuAbilityPreviewContext;

void ItemMenu_SetAbilityPreviewInputEnabled(u32 v)
{
    G *g = gItemMenuAbilityPreviewContext;
    Z *z;
    if (g == 0 || (z = g->f10) == 0) {
        return;
    }
    if (z->f7c != 0) {
        z->f7c->f = v;
    }
    g->f10->f1d7 = v != 0;
}
