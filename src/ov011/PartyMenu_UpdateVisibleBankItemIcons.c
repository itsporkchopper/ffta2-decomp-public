#include "types.h"

typedef struct {
    u16 *p;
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
    u8 b80 : 8;
    u8 pad[3];
    u32 f0 : 1;
} Rec;

typedef struct {
    u8 pad[0x80];
    Rec r;
} Slot;

typedef struct {
    s8 cur;
    s8 n;
    u8 b2;
    u8 b3;
    u16 h4;
    u16 h6;
    Ent e[8];
    Slot s[8];
} Tab;

typedef struct {
    u8 pad0[0x7c];
    void *map;
    u8 pad80[0x218 - 0x80];
    Tab *tab;
} Self;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} Map;

extern s32 UiList_GetVisibleRowCount(void *);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *, u32);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void PartyMenu_UpdateVisibleBankItemIcons(Self *self) {
    Slot *s;
    s32 i;
    u32 v;
    Ent *e;
    Tab *t;
    u16 *p;
    s32 w, w2;
    Map *m;
    t = self->tab;
    v = 0;
    e = &t->e[t->cur];
    i = 0;
    goto cond;
body:
    m = (Map *)self->map;
    if (m != 0) {
        w = m->h9e * m->ha6 + (m->ha8 + m->ha2);
    } else {
        w = 0;
    }
    w2 = i + w;
    if (w2 >= e->cnt) {
        return;
    }
    s = &t->s[i];
    p = e->item[e->idx[w2]].p;
    if (p != 0) {
        v = *p;
    }
    s->r.b80 = ItemIcon_CopyTextureAndGetPaletteIndex(s, v);
    i++;
    s->r.f0 = 1;
cond:
    if (i < UiList_GetVisibleRowCount(self->map)) goto body;
}
