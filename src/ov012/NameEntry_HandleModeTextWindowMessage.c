#include "name_entry_input_presets.h"

extern u16 gNameEntryModeTextMessageIds[];
extern u16 gNameEntryModeTextElementIds[];
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern UiElement *UiElement_FindById(void *, u32);
extern void UiText_SetMessage(UiElement *, u32, s32);
extern void UiElement_SetVisibleWithChildren(UiElement *, u8);
extern void UiObj_SetRect(NameEntryPanelWindow *, s32, s32, s32, s32);
extern void UiObj_ConfigureTransitions(NameEntryPanelWindow *, UiTransitionPreset *);
extern void UiObj_ShowTree(NameEntryPanelWindow *);
extern void UiObj_HideTree(NameEntryPanelWindow *);
extern void UiObj_Destroy(NameEntryPanelWindow *);
extern s32 Stub_ReturnZero(NameEntryPanelWindow *, s32);

s32 NameEntry_HandleModeTextWindowMessage(NameEntryPanelWindow *self, u32 *msg) {
    switch (msg[0]) {
    case 1: {
        UiLayoutHeader *layoutRect;
        UiTransitionPreset transitions;
        u32 resourceArg;
        s32 i;
        self->nameEntryMode = msg[1];
        resourceArg = msg[2];
        layoutRect = self ? UiElements_BuildFromLayout(&self->header.object.elementStorage, resourceArg, 9, self) : 0;
        UiText_SetMessage(UiElement_FindById(&self->header.object.elementStorage, 0), gNameEntryModeTextMessageIds[self->nameEntryMode], 0);
        i = 0;
        goto cond;
    body:
        UiElement_SetVisibleWithChildren(UiElement_FindById(&self->header.object.elementStorage, gNameEntryModeTextElementIds[i]), self->nameEntryMode == i);
        i++;
    cond:
        if (i < 2) goto body;
        self->header.lifecycleWord = 0;
        UiObj_SetRect(self, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitions = gNameEntryModeMessageTransitions;
        UiObj_ConfigureTransitions(self, &transitions);
        UiObj_ShowTree(self);
        if (self != 0) self->header.object.renderDepthBase = 0x4a38;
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
