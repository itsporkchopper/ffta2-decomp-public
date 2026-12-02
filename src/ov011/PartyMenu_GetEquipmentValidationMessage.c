#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 *context;
    u8 pad80[0xc];
    u32 itemId : 16;
    u32 b16 : 1;
    u32 equipmentSlotIndex;
} Self;

typedef struct {
    u16 itemId;
    u8 a;
    u8 b;
} EquipmentCandidateView;

extern s32 Unit_CheckEquipmentCandidate(void *, void *, u32, u32 *);
extern s32 PartyMenu_SelectItemValidationMessageId(s32, u16);

s32 PartyMenu_GetEquipmentValidationMessage(Self *self) {
    EquipmentCandidateView candidate;
    if (self->b16) {
        return 0xcb73;
    }
    candidate.itemId = self->itemId;
    candidate.a = 0;
    candidate.b = 1;
    return PartyMenu_SelectItemValidationMessageId(
        Unit_CheckEquipmentCandidate(**(void ***)(self->context + 0x6c), &candidate, (u8)self->equipmentSlotIndex, 0),
        (u16)self->itemId);
}
