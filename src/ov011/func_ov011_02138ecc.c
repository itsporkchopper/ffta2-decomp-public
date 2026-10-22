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

extern s32 func_020b3968(void *);
extern u32 func_020a51d4(void *, u32);

#pragma opt_strength_reduction off
void func_ov011_02138ecc(Self *self) {
    Tab *t = self->tab;
    u32 v = 0;
    Ent *e = &t->e[t->cur];
    s32 i = 0;
    goto cond;
body:
    {
        Map *m = (Map *)self->map;
        s32 w;
        Slot *s;
        u16 *p;
        if (m != 0) {
            w = m->h9e * m->ha6 + (m->ha8 + m->ha2);
        } else {
            w = 0;
        }
        w = i + w;
        if (w >= e->cnt) {
            return;
        }
        s = &t->s[i];
        p = e->item[e->idx[w]].p;
        if (p != 0) {
            v = *p;
        }
        s->r.b80 = func_020a51d4(s, v);
        i++;
        s->r.f0 = 1;
    }
cond:
    if (i < func_020b3968(self->map)) goto body;
}
