#include "types.h"
#include "ui_list.h"


typedef struct {
    u8 pad8e[0x8e];
    u16 h8e;
} Ent;

typedef struct {
    u8 pad0[0x1e8];
    void (*refreshCallback)(void *);
    u8 pad1ec[0x218 - 0x1ec];
    u8 *rows;
    u32 windowFlags;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(void *);
extern s32 Unit_ClearEquipmentAbility(u8 *unit, s32 proposedAbilityId);
extern void PartyMenu_DispatchWindowCallback(void *, s32);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);

void PartyMenu_ApplyAbilityCategoryClear(u8 *window, s32 n) {
    Self *self = (Self *)window;
    UiList *listChild = *(UiList **)(window + 0x7c);
    s32 selectedRowIndex;
    u8 *row;
    u8 *unit;
    if (listChild == 0) {
        selectedRowIndex = 0;
    } else {
        selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
    }
    row = self->rows + selectedRowIndex * 0x94;
    unit = PartyMenu_GetSelectedEntry(self);
    switch (*(u16 *)(row + 0x8e)) {
    case 0x61:
        unit[0xf] = 0;
        break;
    case 0x63:
        *(u16 *)(unit + 0x4e) = 0;
        break;
    case 0x64:
        Unit_ClearEquipmentAbility(unit, 0);
        break;
    }
    self->windowFlags |= 0x800;
    if (self->refreshCallback != 0) {
        self->refreshCallback(self);
    }
    self->windowFlags &= ~0x800;
    PartyMenu_DispatchWindowCallback(self, n);
    ItemInfo_RequestRefresh();
    Sound_PlayMenuHenseiEffect(1);
}
