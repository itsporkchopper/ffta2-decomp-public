#include "ui_object.h"
#include "ui_list.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 rowIndex;
} PartyMenuListSelectionMessageView;

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 abilityGroupId : 16;
    u32 pct : 8;
    u32 f24 : 1;
    s32 selectable : 1;
    u32 rest : 6;
} PartyMenuAbilityGroupRowAccess;


typedef struct {
    UiObj base;
    UiList *listChild;
    u8 pad80[0x218 - 0x80];
    PartyMenuAbilityGroupRowAccess *groupRows;
} PartyMenuAbilityGroupWindowAccess;

extern u8 *PartyMenu_GetSelectedEntry(PartyMenuAbilityGroupWindowAccess *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuAbilityGroupWindowAccess *);
extern u8 *UiElement_FindById(void *, s32);
extern void *Msg_GetString(u16, s32, s32);
extern void UiText_SetString(void *, void *, s32);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);

s32 PartyMenu_ApplyAbilityGroupSelection(PartyMenuAbilityGroupWindowAccess *self, PartyMenuListSelectionMessageView *msg) {
    PartyMenuAbilityGroupRowAccess *groupRow = &self->groupRows[msg->rowIndex];
    u8 *groupLabelElement;
    if (self->listChild != 0) {
        self->listChild->confirmSoundId = -1;
    }
    if (!groupRow->selectable) {
        return 1;
    }
    PartyMenu_GetSelectedEntry(self)[0xf] = groupRow->abilityGroupId;
    groupLabelElement = UiElement_FindById(&self->base.elementStorage, 0x10);
    UiText_SetString(groupLabelElement, Msg_GetString(groupRow->abilityGroupId + 0x7d0, 0, 0), 0);
    ItemInfo_RequestRefresh();
    Sound_PlayMenuHenseiEffect(0);
    PartyMenu_BeginLinkedWindowHide(self);
    return 0;
}
