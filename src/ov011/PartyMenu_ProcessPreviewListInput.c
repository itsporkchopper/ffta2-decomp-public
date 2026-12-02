#include "pad.h"
#include "party_menu.h"

extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiList_HandleInput(void *, u32, u32, u32, u32);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(void *, u32);

void PartyMenu_ProcessPreviewListInput(PartyMenuListWindow *self) {
    u32 repeatedKeys;
    u32 pressedKeys;
    u32 heldKeys;
    u32 touchFlags;
    u16 viewCode;
    pressedKeys = Pad_GetPressed();
    repeatedKeys = Pad_GetRepeat();
    heldKeys = Pad_GetHeld();
    touchFlags = Touch_GetFlags();
    if (touchFlags & 2) {
        if (UiTextPanel_GetTouchStateById(0x49) == 3) {
            pressedKeys = 0x100;
        } else if (UiTextPanel_GetTouchStateById(0x41) == 3) {
            pressedKeys = 2;
        } else if (UiTextPanel_GetTouchStateById(0x20) == 3) {
            pressedKeys = 0x800;
        } else if (UiTextPanel_GetTouchStateById(0x25) == 3) {
            repeatedKeys = 0x100;
        }
    }
    if (UiList_HandleInput(self->listChild, pressedKeys, repeatedKeys, heldKeys, touchFlags) != 0) {
        return;
    }
    if (pressedKeys & 0x800) {
        UiTextPanel_SetPaletteFlashEnabledById(0x20, 1);
        Sound_PlayMenuEffect(8);
        UiList_SendIndexedControlEvent(self->listChild, 0x8003);
        return;
    }
    viewCode = self->context->viewCode;
    if (viewCode == 0xf) {
        if (self->requestArguments[1] != 0x65) {
            if (self->requestArguments[1] != 0x60 && self->requestArguments[1] != 0x61 && self->requestArguments[1] != 0x62) {
                return;
            }
            if (!(repeatedKeys & 0x300)) {
                return;
            }
            self->repeatInputBits = repeatedKeys;
            UiList_SendIndexedControlEvent(self->listChild, 0x8004);
            return;
        }
    } else {
        if (viewCode != 0xd) {
            return;
        }
        if (self->requestArguments[2] == -1) {
            return;
        }
    }
    if (pressedKeys & 0x100) {
        Sound_PlayMenuEffect(8);
        UiList_SendIndexedControlEvent(self->listChild, 0x8002);
        return;
    }
    if (viewCode != 0xd) {
        return;
    }
    if (!(pressedKeys & 0x200)) {
        return;
    }
    UiList_SendIndexedControlEvent(self->listChild, 0x8005);
}
