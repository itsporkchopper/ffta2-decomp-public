#include "types.h"

typedef struct {
    void *p;
    u32 w4;
    u32 w8;
    u32 wc;
} Item;

typedef struct {
    Item item[0x90];
    u8 idx[0x90];
    s16 cnt;
    s16 h992;
    s16 h994;
    s16 h996;
} Ent;

typedef struct {
    s8 cur;
    s8 n;
    u8 b2;
    u8 b3;
    u16 h4;
    u16 h6;
    Ent e[1];
} Tab;

typedef struct {
    u8 pad0[0x218];
    Tab *tab;
} Self;

#pragma opt_strength_reduction off
s32 PartyMenu_FindLastNonemptyBank(Self *self) {
    Tab *t = self->tab;
    s32 r = -1;
    s32 i = 0;
    goto cond;
body:
    if (t->e[i].cnt > 0) {
        r = i;
    }
    i++;
cond:
    if (i < ((volatile Tab *)t)->n) goto body;
    return r;
}
