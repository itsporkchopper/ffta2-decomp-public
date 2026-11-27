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
    s8 cur;
    s8 n;
    u8 b2;
    u8 b3;
    u16 h4;
    s16 h6;
    Ent e[8];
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
    u8 pad0[0x5ec];
    u16 h5ec;
    u8 pad5ee[0x600 - 0x5ee];
    u16 h600;
    u8 pad602;
    u8 b603;
    u8 pad604[0x620 - 0x604];
    s32 pad620 : 12;
    s32 f12 : 1;
    s32 pad13 : 1;
    s32 f14 : 1;
} Rec;

typedef struct {
    u8 pad0[8];
    u32 w8;
} Obj;

typedef struct {
    u8 pad0[0x7c];
    Map *map;
    u8 pad80[4];
    Rec *rec;
    u8 pad88[0x214 - 0x88];
    s32 w214;
    Tab *tab;
    s32 pad21c_lo : 13;
    s32 f13 : 1;
    s32 f14 : 1;
    s32 f15 : 1;
    s32 f16 : 1;
    s32 f17 : 1;
} Self;

extern void PartyMenu_EnsureAndClearWindowStorage(Self *, s32);
extern Obj *UiElement_FindById(void *, s32);
extern void PartyMenu_BuildBankedItemRows(Self *);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void PartyMenu_UpdateVisibleBankItemIcons(Self *);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_SetComparisonItem(u32);
extern void ItemInfo_ShowItemComparison(u32);
extern void ItemInfo_RequestUnitToItemViewTransition(u32);
extern void PartyMenu_ShowListMessagePanel(Self *, s32);
extern void PartyMenu_ShowBankedItemMessagePanel(Self *);

s32 PartyMenu_PrepareBankedItemListWindow(Self *self) {
    Tab *t;
    Ent *e;
    Map *m;
    s32 w;
    u16 *p;
    u32 v;
    u16 h;
    PartyMenu_EnsureAndClearWindowStorage(self, 0x510c);
    t = self->tab;
    t->h6 = -1;
    h = self->rec->h5ec;
    if (h == 0xe) {
        self->rec->h600 = 3;
        t->b3 = 0;
        t->n = 8;
    } else {
        if (h == 0x13) {
            self->rec->h600 = h;
            self->rec->b603 = 0x37;
        }
        if (self->rec->h5ec != 0x16) {
            t->b3 = 1;
        } else {
            Obj *o;
            t->b3 = 2;
            o = UiElement_FindById((u8 *)self + 0x24, 0x12);
            o->w8 |= 0x40000000;
        }
        t->n = 8;
    }
    self->f13 = 1;
    self->w214 = 0;
    self->f16 = 0;
    self->f15 = 0;
    t->cur = -1;
    PartyMenu_BuildBankedItemRows(self);
    t = self->tab;
    e = &t->e[t->cur];
    m = self->map; UiList_ConfigureGrid(m, m->h9e, e->cnt == 0 ? 1 : e->cnt, 0);
    PartyMenu_UpdateVisibleBankItemIcons(self);
    m = self->map;
    if (m != 0) {
        w = m->h9e * (m->ha6 + m->ha4) + (m->ha8 + m->ha2);
    } else {
        w = 0;
    }
    p = e->item[e->idx[w]].p;
    if (p != 0) {
        v = *p;
    } else {
        v = 0;
    }
    h = self->rec->h5ec;
    if (h == 0xe) {
        if (ItemInfo_GetDetailView() == 2) {
            ItemInfo_SetComparisonItem(v);
        } else {
            ItemInfo_ShowItemComparison(v);
        }
    } else if (h != 0x16) {
        if (!self->rec->f12) {
            if (!self->rec->f14) {
                self->f16 = 1;
                self->rec->f14 = 1;
            }
            ItemInfo_RequestUnitToItemViewTransition(v);
        }
    }
    self->rec->f12 = 0;
    PartyMenu_ShowListMessagePanel(self, 0);
    if (!self->f17) {
        PartyMenu_ShowBankedItemMessagePanel(self);
    }
    return 0;
}
