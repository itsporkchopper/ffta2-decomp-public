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
    u16 h6;
    Ent e[8];
    u8 pad[0x440];
    u32 f17pad : 17;
    u32 f17 : 1;
} Tab;

typedef struct Map Map;
struct Map {
    u8 pad0[0x7c];
    u8 *p7c;
    u8 pad80[0x9e - 0x80];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
};

typedef struct {
    u8 pad0[0x7c];
    Map *map;
    u8 pad80[0x218 - 0x80];
    Tab *tab;
} Self;

extern void Sound_PlayMenuHenseiEffect(s32);
extern void Inventory_SortItemEntryArrays(s32);
extern void PartyMenu_BuildBankedItemRows(Self *);
extern void PartyMenu_UpdateVisibleBankItemIcons(Self *);
extern void UiElements_ClearTextUploadMarks(void *);

void PartyMenu_SortInventoryAndRebuildBanks(Self *self) {
    Tab *t = self->tab;
    Ent *e;
    Map *m;
    s32 w;
    u16 *p;
    Sound_PlayMenuHenseiEffect(3);
    t->h4 = 0;
    e = &self->tab->e[self->tab->cur];
    m = self->map;
    if (m != 0) {
        w = m->h9e * (m->ha6 + m->ha4) + (m->ha8 + m->ha2);
    } else {
        w = 0;
    }
    p = e->item[e->idx[w]].p;
    if (p != 0) {
        t->h4 = *p;
        t->cur = -1;
    }
    Inventory_SortItemEntryArrays(0);
    t->f17 = 1;
    PartyMenu_BuildBankedItemRows(self);
    t->f17 = 0;
    PartyMenu_UpdateVisibleBankItemIcons(self);
    if (self->map != 0 && self->map->p7c != 0) {
        UiElements_ClearTextUploadMarks(self->map->p7c + 0x24);
    }
}
