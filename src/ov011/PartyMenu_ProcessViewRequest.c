#include "party_menu.h"

extern void MapCursor_SetMode(s32);
extern void MapCursor_SetSuspended(s32);
extern s32 PartyMenu_GetEntryMode(void);
extern void Sound_PlayMenuEffect(s32);
extern s32 PartyMenu_ProcessHelpWindowRequest(PartyMenuContext *, s32, s32, s32, s32);
extern s32 Obj_GetStateById(s32);
extern void Obj_RequestOpenById(s32);
extern void Obj_SetCurrentById(s32);
extern void PartyMenu_UpdateTextPanel(PartyMenuContext *);
extern s32 UiWindow_GetSharedMessageWindowState(s32);
extern s32 PartyMenu_CreateViewChoiceWindow(PartyMenuContext *);
extern void PartyMenu_UpdateChoiceAvailability(PartyMenuContext *);
extern void *PartyMenu_GetSlotObject(PartyMenuContext *, s32);
extern void PartyMenu_SetActionRequestCode(void *, u16);
extern void UiObj_ShowTree(void *);
extern void PartyMenu_SetEquipmentWindowParameters(void *, u32, u32);
extern void PartyMenu_ShowWindowAndChildren(PartyMenuListWindow *);

s32 PartyMenu_ProcessViewRequest(PartyMenuContext *self) {
    PartyMenuListWindow *configuredWindow;
    void *slotWindow;
    configuredWindow = 0;
    self->hitTestResumeWindow = 0;
    switch (self->viewCode) {
    case 1:
        self->viewArguments[0] = -1;
        self->viewArguments[1] = -1;
        self->viewArguments[2] = -1;
        MapCursor_SetMode(4);
        MapCursor_SetSuspended(0);
        if (PartyMenu_GetEntryMode() == 5) {
            Sound_PlayMenuEffect(0xc);
            self->requestedViewCode = 0x14;
            return 0xf;
        }
        PartyMenu_ProcessHelpWindowRequest(self, 1, 0, 1, 1);
        if (self->menuObjectId != -1) {
            if (Obj_GetStateById(self->menuObjectId) == 5) {
                Obj_RequestOpenById(self->menuObjectId);
                Obj_SetCurrentById(self->menuObjectId);
                if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4 || PartyMenu_GetEntryMode() == 6) {
                    PartyMenu_UpdateTextPanel(self);
                }
            }
            if (UiWindow_GetSharedMessageWindowState(0) == 0) {
                return 0x11;
            }
            return 0xb;
        }
        self->menuObjectId = PartyMenu_CreateViewChoiceWindow(self);
        PartyMenu_UpdateChoiceAvailability(self);
        Obj_RequestOpenById(self->menuObjectId);
        Obj_SetCurrentById(self->menuObjectId);
        return 0xb;
    case 2:
    case 3:
    case 20:
        configuredWindow = PartyMenu_GetSlotObject(self, 0);
        break;
    case 13:
        configuredWindow = PartyMenu_GetSlotObject(self, 6);
        break;
    case 14:
    case 18:
    case 19:
    case 22:
        configuredWindow = PartyMenu_GetSlotObject(self, 7);
        break;
    case 4:
    case 5:
        configuredWindow = PartyMenu_GetSlotObject(self, 1);
        break;
    case 15:
        configuredWindow = PartyMenu_GetSlotObject(self, 0xb);
        break;
    case 16:
        configuredWindow = PartyMenu_GetSlotObject(self, 0xd);
        break;
    case 17:
        configuredWindow = PartyMenu_GetSlotObject(self, 0xc);
        break;
    case 9:
        configuredWindow = PartyMenu_GetSlotObject(self, 2);
        break;
    case 6:
        configuredWindow = PartyMenu_GetSlotObject(self, 5);
        break;
    case 8:
    case 10:
    case 12:
        slotWindow = PartyMenu_GetSlotObject(self, 3);
        if (slotWindow != 0) {
            PartyMenu_SetActionRequestCode(slotWindow, self->viewCode);
            UiObj_ShowTree(slotWindow);
            return 0x10;
        }
        break;
    case 7:
        slotWindow = PartyMenu_GetSlotObject(self, 4);
        if (slotWindow != 0) {
            UiObj_ShowTree(slotWindow);
            return 0x10;
        }
        break;
    case 21:
        slotWindow = PartyMenu_GetSlotObject(self, 0xe);
        if (slotWindow != 0) {
            PartyMenu_SetEquipmentWindowParameters(slotWindow, self->viewArguments[0], self->viewArguments[1]);
            UiObj_ShowTree(slotWindow);
            return 0x10;
        }
        break;
    }
    if (configuredWindow != 0) {
        { u32 argument2 = self->viewArguments[2]; u32 argument1 = self->viewArguments[1]; u32 argument0 = self->viewArguments[0];
        configuredWindow->requestArguments[0] = argument0;
        configuredWindow->requestArguments[1] = argument1;
        configuredWindow->requestArguments[2] = argument2; }
        PartyMenu_ShowWindowAndChildren(configuredWindow);
        return 0x10;
    }
    self->flags.viewRequestPending = 0;
    return 0x10;
}
