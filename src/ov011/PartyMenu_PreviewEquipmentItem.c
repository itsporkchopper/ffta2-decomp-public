#include "types.h"

typedef struct {
    u8 pad0[0x204];
    s32 equipmentSlot;
    u8 pad208[0x21c - 0x208];
    s32 lo : 12;
    s32 f12 : 1;
} PartyMenuEquipmentPreviewAccess;

extern u8 *PartyMenu_GetSelectedEntry(PartyMenuEquipmentPreviewAccess *);
extern void ItemInfo_RequestRefresh(void);
extern void MI_CpuCopy8(void *, void *, s32);
extern u16 ItemInfo_GetItem(void);
extern void ItemInfo_PreviewEquipmentStats(void *);

void PartyMenu_PreviewEquipmentItem(PartyMenuEquipmentPreviewAccess *self) {
    u8 *unit = PartyMenu_GetSelectedEntry(self);
    u16 equipmentIds[5];
    s32 i;
    if (self->f12) {
        return;
    }
    if (unit == 0) {
        return;
    }
    ItemInfo_RequestRefresh();
    MI_CpuCopy8(unit + 0x44, equipmentIds, 10);
    i = 0;
    goto cond;
body:
    if (i == self->equipmentSlot) {
        equipmentIds[i] = ItemInfo_GetItem();
        goto done;
    }
    i++;
cond:
    if (i < 5) goto body;
done:
    ItemInfo_PreviewEquipmentStats(equipmentIds);
}
