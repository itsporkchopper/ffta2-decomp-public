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
    u16 h6;
    Ent e[8];
    u8 pad[0x440];
    s32 f17pad : 17;
    s32 f17 : 1;
} Tab;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} Map;

typedef struct {
    u8 pad0[0x7c];
    Map *map;
    u8 pad80[0x204 - 0x80];
    s32 w204;
    s32 w208;
    u8 pad20c[0x214 - 0x20c];
    s32 w214;
    Tab *tab;
} Self;

extern void *PartyMenu_GetSelectedEntry(Self *);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedCategorySevenEntries(void);
extern u16 *Inventory_GetOwnedEntryByOrdinal(s32);
extern s32 ItemMenu_GetItemCategory(u32);
extern u32 Unit_CheckEquipmentCandidate(void *, void *, u32, u32 *);
typedef struct {
    u32 pad : 2;
    u32 b2 : 1;
} Flags;

extern Flags *SaveData_GetMenuOptionFlags(void);
extern u32 Msg_GetString(u16, s32, s32);
extern u16 *Unit_GetProperty(void *, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void PartyMenu_BuildBankedItemRows(Self *self) {
    void *o = PartyMenu_GetSelectedEntry(self);
    Tab *t = self->tab;
    Ent *e;
    u16 *p;
    Item *it;
    s32 j;
    s32 i;
    u32 z;
    u16 total;
    u32 flag;
    u16 v;
    s32 m1;
    total = Inventory_CountOwnedEquipmentEntries() + Inventory_CountOwnedCategorySevenEntries();
    z = 0;
    i = 0;
    t->b2 = self->w204;
    flag = 1;
    e = &t->e[0];
    goto c1;
b1:
    e->cnt = 0;
    e->h994 = 0;
    e->h996 = 0;
    i++;
    e++;
c1:
    if (i < t->n) goto b1;
    j = 0;
    goto c2;
b2:
    p = Inventory_GetOwnedEntryByOrdinal(j);
    e = &t->e[0];
    i = 0;
    goto c3;
b3:
    it = &e->item[e->cnt];
    if (t->b3 == 0 && i == 7) {
        goto next3;
    }
    if (i != ItemMenu_GetItemCategory(*p)) {
        goto next3;
    }
    if (e->cnt >= 0x90) {
        goto next2;
    }
    if (t->b3 == 0) {
        z = Unit_CheckEquipmentCandidate(o, p, t->b2, &flag);
        if (SaveData_GetMenuOptionFlags()->b2 == 1 && flag == 0) {
            goto next3;
        }
    }
    it->p = p;
    it->w8 = z;
    it->f0 = flag;
    it->w4 = Msg_GetString(*it->p + 0x2af8, 0, 0);
    e->idx[e->cnt] = e->cnt;
    e->cnt = e->cnt + 1;
    goto next2;
next3:
    i++;
    e++;
c3:
    if (i < t->n) goto b3;
next2:
    j++;
c2:
    if (j < total) goto b2;
    v = 0;
    if (t->b3 == 0) {
        u16 *q = Unit_GetProperty(o, 0x25);
        if (q != 0) {
            v = q[t->b2];
        }
        if (self->w208 > 0) {
            v = self->w208;
        }
    } else {
        if (self->w208 > 0) {
            v = self->w208;
        }
        if (t->f17) {
            v = t->h4;
        }
    }
    if (v != 0) {
        e = &t->e[0];
        j = 0;
        goto c4;
b4:
        if (t->cur != -1) {
            goto done4;
        }
        i = 0;
        goto c5;
b5:
        it = &e->item[e->idx[i]];
        if (it->p != 0 && *it->p == v) {
            s32 w;
            Map *m;
            t->cur = j;
            self->w214 = i;
            UiList_SetScrollAndSelection(self->map, 0, i, 0);
            m = self->map;
            if (m != 0) {
                w = m->h9e * m->ha6 + (m->ha8 + m->ha2);
            } else {
                w = 0;
            }
            e->h994 = w;
            m = self->map;
            if (m != 0) {
                w = m->h9e * (m->ha6 + m->ha4) + (m->ha8 + m->ha2);
            } else {
                w = 0;
            }
            e->h996 = w;
            goto next4;
        }
        i++;
c5:
        if (i < ((volatile Ent *)e)->cnt) goto b5;
next4:
        j++;
        e++;
c4:
        if (j < t->n) goto b4;
    }
done4:
    m1 = -1;
    j = 0;
    goto c6;
b6:
    if (t->e[j].cnt > 0) {
        if (t->cur == m1) {
            t->cur = j;
            goto end6;
        }
    }
    j++;
c6:
    if (j < ((volatile Tab *)t)->n) goto b6;
end6:
    if (t->cur == m1) {
        t->cur = 0;
    }
}
