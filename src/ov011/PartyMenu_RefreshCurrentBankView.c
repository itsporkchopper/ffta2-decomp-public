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
} Map;

typedef struct {
    u8 pad0[0x7c];
    Map *map;
    u8 pad80[0x1d0 - 0x80];
    void *w1d0;
    u8 pad1d4[0x218 - 0x1d4];
    Tab *tab;
} Self;

extern void PartyMenu_LayoutBankTabs(void *, s32, s32);
extern void UiList_ConfigureGrid(void *, s32, s32, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern void PartyMenu_UpdateVisibleBankItemIcons(Self *);

void PartyMenu_RefreshCurrentBankView(Self *self) {
    Tab *t = self->tab;
    Ent *e = &t->e[t->cur];
    Map *m;
    PartyMenu_LayoutBankTabs(self->w1d0, t->cur, 0);
    m = self->map;
    UiList_ConfigureGrid(m, m->h9e, e->cnt, 0);
    UiList_SetScrollAndSelection(self->map, e->h994, e->h996, 1);
    PartyMenu_UpdateVisibleBankItemIcons(self);
}
