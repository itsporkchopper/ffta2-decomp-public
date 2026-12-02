#include "types.h"

typedef struct {
    u16 *p;
    u32 w4;
    u32 w8;
    u32 wc;
} PartyMenuBankedSlotAccess;

typedef struct {
    PartyMenuBankedSlotAccess item[0x90];
    u8 idx[0x90];
    s16 rowCount;
    s16 h992;
    s16 h994;
    s16 h996;
} PartyMenuEquipmentBankAccess;

typedef struct {
    s8 activeBankIndex;
    s8 n;
    u8 equipmentSlot;
    u8 bankContentMode;
    u16 h4;
    s16 h6;
    PartyMenuEquipmentBankAccess banks[8];
} PartyMenuBankedSelectionAccess;

typedef struct {
    u8 pad0[0x218];
    PartyMenuBankedSelectionAccess *listState;
} PartyMenuEquipmentSelectionAccess;

extern u8 *PartyMenu_GetSelectedEntry(PartyMenuEquipmentSelectionAccess *);
extern void MI_CpuCopy8(void *, void *, s32);
extern void ItemInfo_PreviewEquipmentStats(void *);

void PartyMenu_PreviewEquipmentSelection(PartyMenuEquipmentSelectionAccess *self, u16 previewItemId) {
    PartyMenuBankedSelectionAccess *listState = self->listState;
    u8 *unit = PartyMenu_GetSelectedEntry(self);
    PartyMenuEquipmentBankAccess *bank = &self->listState->banks[self->listState->activeBankIndex];
    u16 equipmentIds[5];
    s32 i;
    if (listState->bankContentMode != 0) {
        return;
    }
    MI_CpuCopy8(unit + 0x44, equipmentIds, 10);
    i = 0;
    goto cond;
body:
    if (i == listState->equipmentSlot) {
        if (bank->rowCount > 0) {
            equipmentIds[i] = previewItemId;
        }
    }
    i++;
cond:
    if (i < 5) goto body;
    ItemInfo_PreviewEquipmentStats(equipmentIds);
}
