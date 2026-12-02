#include "ui_object.h"
#include "ui_list.h"

typedef struct {
    s16 currentGroupIndex;
    s16 groupCount;
    u32 groupSelectors[32];
} PartyMenuAbilityGroupTabView;


typedef struct {
    UiObj base;
    UiList *listWidget;
    u8 pad80[0x200 - 0x80];
    u16 cycleKeys;
    u8 pad202[0x218 - 0x202];
    PartyMenuAbilityGroupTabView *abilityGroupTab;
} Self;

extern void Sound_PlayMenuEffect(s32);
extern u32 PartyMenu_BuildAbilityRows(Self *, u8, u16 *, s32 *);
extern void *UiElement_FindById(void *, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern void UiText_SetString(void *, u32, s32);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);

void PartyMenu_CycleDisplayedAbilityGroup(Self *self) {
    PartyMenuAbilityGroupTabView *groupTab = self->abilityGroupTab;
    u16 headingMessageId = 0;
    u32 rowCount;
    void *headingElement;
    if (groupTab->groupCount <= 1) {
        Sound_PlayMenuEffect(0xa);
        return;
    }
    if (self->cycleKeys & 0x100) {
        groupTab->currentGroupIndex = groupTab->currentGroupIndex + 1;
        if (groupTab->currentGroupIndex > groupTab->groupCount - 1) {
            groupTab->currentGroupIndex = 0;
        }
    } else if (self->cycleKeys & 0x200) {
        groupTab->currentGroupIndex = groupTab->currentGroupIndex - 1;
        if (groupTab->currentGroupIndex < 0) {
            groupTab->currentGroupIndex = groupTab->groupCount - 1;
        }
    }
    rowCount = PartyMenu_BuildAbilityRows(self, groupTab->groupSelectors[groupTab->currentGroupIndex], &headingMessageId, 0);
    headingElement = UiElement_FindById(&self->base.elementStorage, 0x15);
    UiText_SetString(headingElement, Msg_GetString(headingMessageId, 0, 0), 0);
    UiList_ConfigureGrid(self->listWidget, self->listWidget->columnCount, (u16)rowCount, 0);
    UiList_SetScrollAndSelection(self->listWidget, 0, 0, 1);
    Sound_PlayMenuEffect(8);
}
