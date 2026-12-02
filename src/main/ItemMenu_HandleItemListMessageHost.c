#include "types.h"
typedef struct { u8 pad[0x84]; u8 panelStateBits; } O;
extern void UiTextPanel_Show(s32 groupSelector, s32 panelId, s32 messageId, s32 verticalSlotIndex);
extern void UiTextPanel_HideById(s32 panelId);
extern s32 Stub_ReturnZero(void *o, s32 a);
s32 ItemMenu_HandleItemListMessageHost(O *self, s32 *message)
{
    switch (*message) {
    case 1:
        self->panelStateBits &= ~2;
        break;
    case 3:
        UiTextPanel_Show(1, 0x49, 0x23c3, 0);
        break;
    case 5:
        self->panelStateBits |= 2;
        break;
    case 4:
        UiTextPanel_HideById(0x49);
        self->panelStateBits &= ~2;
        self->panelStateBits &= ~4;
        break;
    case 6:
        self->panelStateBits |= 4;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
