#include "types.h"

typedef struct {
    u16 *p;
    u32 w4;
    u32 w8;
    s32 f0 : 1;
    s32 f1 : 1;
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
    u8 pad0[0x7c];
    u8 *p7c;
} Map;

typedef struct {
    u8 pad0[0x7c];
    Map *map;
    u8 pad80[0x1cc - 0x80];
    void *w1cc;
    u8 pad1d0[0x218 - 0x1d0];
    Tab *tab;
} Self;

typedef struct {
    u32 w0;
    u32 w4;
    s32 w8;
} Msg;

extern void *PartyMenu_GetSelectedEntry(Self *);
extern void UiElements_ClearTextUploadMarks(void *);
extern void PartyMenu_UpdateBankedItemHelp(void *, u32);
extern void ItemInfo_SetComparisonItem(u32);
extern void PartyMenu_PreviewEquipmentSelection(Self *, u32);
extern void PartyMenu_UpdateVisibleBankItemIcons(Self *);

#pragma opt_lifetimes off
s32 PartyMenu_UpdateBankedItemSelectionPreview(Self *self, Msg *m) {
    u32 v;
    Ent *e;
    s32 i;
    s32 k;
    u16 *p;
    PartyMenu_GetSelectedEntry(self);
    v = 0;
    e = &self->tab->e[self->tab->cur];
    if (e->item[e->h992].f1) {
        e->idx[m->w8] = e->h992;
        k = 0;
        i = 0;
        goto cond;
body:
        if (i == m->w8) {
            i++;
            goto cond;
        }
        if (k == e->h992) {
            k++;
            goto cond;
        }
        e->idx[i] = k;
        i++;
        k++;
cond:
        if (i < e->cnt) goto body;
        if (self->map != 0 && self->map->p7c != 0) {
            UiElements_ClearTextUploadMarks(self->map->p7c + 0x24);
        }
    }
    p = e->item[e->idx[m->w8]].p;
    if (p != 0) {
        v = *p;
    }
    PartyMenu_UpdateBankedItemHelp(self->w1cc, v);
    ItemInfo_SetComparisonItem(v);
    PartyMenu_PreviewEquipmentSelection(self, v);
    PartyMenu_UpdateVisibleBankItemIcons(self);
    return 0;
}
