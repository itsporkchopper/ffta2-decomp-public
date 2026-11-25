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
    u8 pad0[0x218];
    Tab *tab;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern void MI_CpuCopy8(void *, void *, s32);
extern void ItemInfo_PreviewEquipmentStats(void *);

void PartyMenu_PreviewEquipmentSelection(Self *self, u16 v) {
    Tab *t = self->tab;
    u8 *o = PartyMenu_GetSelectedEntry(self);
    Ent *e = &self->tab->e[self->tab->cur];
    u16 buf[5];
    s32 i;
    if (t->b3 != 0) {
        return;
    }
    MI_CpuCopy8(o + 0x44, buf, 10);
    i = 0;
    goto cond;
body:
    if (i == t->b2) {
        if (e->cnt > 0) {
            buf[i] = v;
        }
    }
    i++;
cond:
    if (i < 5) goto body;
    ItemInfo_PreviewEquipmentStats(buf);
}
