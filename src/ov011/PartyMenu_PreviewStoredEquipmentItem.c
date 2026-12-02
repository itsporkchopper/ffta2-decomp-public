#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 equippedItemIds[5];
} PartyMenuEquippedUnitView;

typedef struct {
    PartyMenuEquippedUnitView *unit;
} PartyMenuUnitEntryView;

typedef struct {
    u8 pad[0x6c];
    PartyMenuUnitEntryView *selectedEntry;
} PartyMenuContextPrefixView;

typedef struct {
    u8 pad[0x7c];
    PartyMenuContextPrefixView *context;
    u8 pad80[0xc];
    u32 itemId : 16;
    u32 hi : 16;
    u32 equipmentSlotIndex;
} Self;

extern void MI_CpuCopy8(void *, void *, s32);
extern void ItemInfo_PreviewEquipmentStats(void *);

void PartyMenu_PreviewStoredEquipmentItem(Self *self) {
    u16 previewItemIds[5];
    s32 i;
    MI_CpuCopy8(self->context->selectedEntry->unit->equippedItemIds, previewItemIds, 10);
    i = 0;
    goto cond;
body:
    if (i == self->equipmentSlotIndex) {
        previewItemIds[i] = self->itemId;
    }
    i++;
cond:
    if (i < 5) goto body;
    ItemInfo_PreviewEquipmentStats(previewItemIds);
}
