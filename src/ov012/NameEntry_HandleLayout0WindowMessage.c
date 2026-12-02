#include "name_entry_input_presets.h"

extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(NameEntryPanelWindow *, s32, s32, s32, s32);
extern void UiObj_ConfigureTransitions(NameEntryPanelWindow *, UiTransitionPreset *);
extern void UiObj_ShowTree(NameEntryPanelWindow *);
extern void UiObj_HideTree(NameEntryPanelWindow *);
extern void UiObj_Destroy(NameEntryPanelWindow *);
extern s32 Stub_ReturnZero(NameEntryPanelWindow *, s32);

s32 NameEntry_HandleLayout0WindowMessage(NameEntryPanelWindow *self, u32 *msg) {
    switch (msg[0]) {
    case 1: {
        UiLayoutHeader *layoutRect;
        UiTransitionPreset transitions;
        u32 layoutResourceId;
        self->nameEntryMode = msg[1];
        layoutResourceId = msg[2];
        layoutRect = self ? UiElements_BuildFromLayout(&self->header.object.elementStorage, layoutResourceId, 0, self) : 0;
        self->header.lifecycleWord = 0;
        UiObj_SetRect(self, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitions = gNameEntryLayout0WindowTransitionPreset;
        UiObj_ConfigureTransitions(self, &transitions);
        UiObj_ShowTree(self);
        if (self != 0) self->header.object.renderDepthBase = 0x55f0;
        break;
    }
    case 5:
        self->header.lifecycle.ready = 1;
        break;
    case 8:
        if (self->header.lifecycle.closeRequested) {
            UiObj_HideTree(self);
            self->header.lifecycle.closeRequested = 0;
        }
        break;
    case 6:
        self->header.lifecycle.closed = 1;
        if (self->header.lifecycle.destroyWhenClosed) UiObj_Destroy(self);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
