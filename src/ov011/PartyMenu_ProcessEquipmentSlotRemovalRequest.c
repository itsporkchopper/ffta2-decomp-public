#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
} PartyMenuContextPrefixView;

typedef struct {
    u8 pad0[0x8c];
    u16 itemId;
    u8 pad8e[0x94 - 0x8e];
} PartyMenuItemRowEntryView;

typedef struct {
    u8 pad0[0x84];
    PartyMenuContextPrefixView *context;
    u8 pad88[0x212 - 0x88];
    u16 messageId;
    u8 pad214[0x218 - 0x214];
    PartyMenuItemRowEntryView *rowStorage;
} PartyMenuWindowPrefixView;

extern void *PartyMenu_GetSelectedEntry(PartyMenuWindowPrefixView *);
extern void Sound_PlayMenuEffect(s32);
extern s32 Unit_GetEquipmentSlotAbilityLossMask(void *, s32);
extern s32 PartyMenu_ApplyEquipmentSlotRemoval(PartyMenuWindowPrefixView *, u32 *);

s32 PartyMenu_ProcessEquipmentSlotRemovalRequest(PartyMenuWindowPrefixView *self, u32 *msg) {
    PartyMenuItemRowEntryView *rowEntry = &self->rowStorage[msg[2]];
    void *unit = PartyMenu_GetSelectedEntry(self);
    if (self->context->viewCode != 3 && self->context->viewCode != 0x14) {
        return 0;
    }
    if (rowEntry->itemId == 0) {
        Sound_PlayMenuEffect(0xa);
    } else {
        if (Unit_GetEquipmentSlotAbilityLossMask(unit, (u8)msg[2]) != 0) {
            self->messageId = 0xcb2a;
            return 1;
        }
        PartyMenu_ApplyEquipmentSlotRemoval(self, msg);
    }
    return 0;
}
