#include "types.h"

typedef struct {
    u8 pad0[0x204];
    s32 w204;
    u8 pad208[0x21c - 0x208];
    s32 lo : 12;
    s32 f12 : 1;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern void ItemInfo_RequestRefresh(void);
extern void MI_CpuCopy8(void *, void *, s32);
extern u16 ItemInfo_GetItem(void);
extern void ItemInfo_PreviewEquipmentStats(void *);

void PartyMenu_PreviewEquipmentItem(Self *self) {
    u8 *o = PartyMenu_GetSelectedEntry(self);
    u16 buf[5];
    s32 i;
    if (self->f12) {
        return;
    }
    if (o == 0) {
        return;
    }
    ItemInfo_RequestRefresh();
    MI_CpuCopy8(o + 0x44, buf, 10);
    i = 0;
    goto cond;
body:
    if (i == self->w204) {
        buf[i] = ItemInfo_GetItem();
        goto done;
    }
    i++;
cond:
    if (i < 5) goto body;
done:
    ItemInfo_PreviewEquipmentStats(buf);
}
