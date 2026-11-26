#include "types.h"

typedef struct {
    u8 pad0[0x21c];
    s32 pad : 9;
    s32 f9 : 1;
    s32 f10 : 1;
} Self;

extern void ItemInfo_ShowEquipment(s32);
extern void UiTextPanel_HideById(s32);

void PartyMenu_UpdateAuxiliaryItemPanels(Self *self) {
    if (self->f9) {
        ItemInfo_ShowEquipment(-1);
    }
    if (self->f10) {
        UiTextPanel_HideById(0x20);
    }
}
