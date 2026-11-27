#include "types.h"

typedef struct {
    u16 *p;
    u32 w4;
    u32 w8;
    u32 f0 : 1;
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
    s16 h6;
    Ent e[8];
} Tab;

typedef struct {
    u8 pad0[0x44];
    u16 h44[5];
} Obj;

typedef struct {
    u8 pad0[0x218];
    Tab *tab;
    s32 pad21c_lo : 17;
    s32 f17 : 1;
} Self;

typedef struct {
    u32 w0;
    u32 w4;
    s32 w8;
} Msg;

extern Obj *PartyMenu_GetSelectedEntry(Self *);
extern void Unit_ClearEquipmentForReplacement(void *, u32, u32, s32);
extern u32 Unit_CheckEquipmentCandidate(void *, void *, u32, u32 *);
extern void Unit_SetEquipmentSlot(void *, u32, u32, s32);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_BeginLinkedWindowHide(Self *);

#pragma opt_lifetimes off
void PartyMenu_EquipSelectedBankedItem(Self *self, Msg *m) {
    Ent *e;
    Tab *t;
    u8 ix;
    Item *it;
    Obj *o;
    u32 w;
    u32 flag;
    s32 i;
    t = self->tab;
    e = &t->e[t->cur];
    ix = e->idx[m->w8];
    it = &e->item[ix];
    o = PartyMenu_GetSelectedEntry(self);
    Unit_ClearEquipmentForReplacement(o, t->b2, *e->item[ix].p, 1);
    w = Unit_CheckEquipmentCandidate(o, e->item[ix].p, t->b2, &flag);
    if ((w & 0x20) && flag != 0) {
        i = 0;
        goto cond;
body:
        if (*it->p == o->h44[i]) {
            Unit_ClearEquipmentForReplacement(o, (u8)i, *it->p, 1);
            goto done;
        }
        i++;
cond:
        if (i < 5) goto body;
    }
done:
    Unit_SetEquipmentSlot(o, t->b2, *it->p, 1);
    it->w8 = w;
    it->f0 = flag;
    ItemInfo_RequestRefresh();
    Sound_PlayMenuHenseiEffect(0);
    self->f17 = 0;
    PartyMenu_BeginLinkedWindowHide(self);
}
