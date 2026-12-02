#include "pad.h"
#include "party_menu.h"

extern s32 Obj_GetStateById(s32);
extern s32 PartyMenu_PollUnitCycleInput(PartyMenuContext *, u32);
extern s32 PartyMenu_GetEntryMode(void);
extern s32 HelpWindow_IsClosed(void);
extern s32 HelpWindow_IsReady(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void Sound_PlayMenuEffect(s32);
extern void HelpWindow_RequestClose(void);
extern void UiWindow_HideSharedMessageWindow(s32);
extern void UiTextPanel_HideById(s32);
extern void MapCursor_SetSuspended(s32);
extern void Obj_RequestCloseById(s32);
extern s32 Obj_GetSelectedItemById(s32);
extern s32 Obj_IsCurrentById(s32);
extern void Obj_ClearCurrentById(s32);
extern s32 SaveData_GetFlag(s32);
extern void SaveData_SetFlag(s32, s32);
extern void MapCursor_SetMode(s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 Unit_GetProperty(u32, s32);
extern void PartyMenu_UnloadStoredMessageGroups(PartyMenuContext *);
extern void Msg_LoadGroup(s32, s32, s32);
extern void PartyMenu_ShowMessagePanel(PartyMenuContext *, s32);
extern u16 gTextSubstitutionToken17MessageId;

static inline BOOL chk(u32 unit, s32 propertyId, u32 propertyMask) {
    return (Unit_GetProperty(unit, propertyId) & propertyMask) != 0;
}

s32 PartyMenu_PollCommandSelectionWindow(PartyMenuContext *self) {
    s32 unitCycleTaskState;
    u32 pressedInputBits;
    s32 closeHelpForSelection;
    u32 substitutionMessageId;
    switch (Obj_GetStateById(self->menuObjectId)) {
    case 3:
        unitCycleTaskState = PartyMenu_PollUnitCycleInput(self, (u16)(Pad_GetRepeat() & 0x300));
        if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4 || PartyMenu_GetEntryMode() == 6) {
            if (unitCycleTaskState == 0xb) {
                if (HelpWindow_IsClosed() != 0 || HelpWindow_IsReady() != 0) {
                    pressedInputBits = Pad_GetPressed();
                    if (Touch_GetFlags() & 2) {
                        if (UiTextPanel_GetTouchStateById(0x23) == 3) {
                            pressedInputBits = 0x400;
                        }
                    }
                    if (pressedInputBits & 0x400) {
                        if (self->flags.inventoryEmpty) {
                            Sound_PlayMenuEffect(10);
                        } else {
                            Sound_PlayMenuEffect(1);
                            self->requestedViewCode = 0x12;
                            self->viewArguments[0] = -1;
                            self->viewArguments[1] = -1;
                            self->viewArguments[2] = -1;
                            HelpWindow_RequestClose();
                            UiWindow_HideSharedMessageWindow(0);
                            UiTextPanel_HideById(0x26);
                            UiTextPanel_HideById(0x23);
                            MapCursor_SetSuspended(1);
                            Obj_RequestCloseById(self->menuObjectId);
                        }
                    }
                }
            }
        }
        return unitCycleTaskState;
    case 7:
        if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
            self->requestedViewCode = Obj_GetSelectedItemById(self->menuObjectId);
            if (Obj_IsCurrentById(self->menuObjectId) != 0) {
                Obj_ClearCurrentById(self->menuObjectId);
            }
            switch (self->requestedViewCode) {
            case 5:
                if (SaveData_GetFlag(0x46) == 0) {
                    self->messageWindowFlags = 4;
                    self->messageId = 0xcb7f;
                    SaveData_SetFlag(0x46, 1);
                    self->resumeTaskState = 0x1b;
                    Sound_PlayMenuEffect(1);
                    MapCursor_SetMode(0);
                    UiTextPanel_SetNormalBrightnessById(0x23, 0);
                    HelpWindow_RequestClose();
                    return 0x19;
                }
                break;
            case 8:
            case 12:
                self->messageStackTop = 0;
                self->messageStack[self->messageStackTop] = 0xcb77;
                if (chk(*(u32 *)self->selectedEntry, 8, 0x200)) {
                    self->messageStackTop = self->messageStackTop + 1;
                    self->messageStack[self->messageStackTop] = 0xcb96;
                    substitutionMessageId = Unit_GetProperty(*(u32 *)self->selectedEntry, 0x12) + 0x1770;
                    gTextSubstitutionToken17MessageId = substitutionMessageId;
                    PartyMenu_UnloadStoredMessageGroups(self);
                    Msg_LoadGroup(8, self->storedMessageGroupIds[0] = 6, 1);
                }
                break;
            }
            switch (self->requestedViewCode) {
            case 7:
            case 8:
            case 10:
            case 11:
            case 12:
                closeHelpForSelection = 1;
                break;
            default:
                closeHelpForSelection = 0;
                break;
            }
            if (closeHelpForSelection) {
                self->flags.helpWindowShown = 0;
            }
            if (!self->flags.helpWindowShown) {
                HelpWindow_RequestClose();
            }
            UiTextPanel_HideById(0x26);
            UiTextPanel_HideById(0x23);
            Sound_PlayMenuEffect(1);
            Obj_RequestCloseById(self->menuObjectId);
        }
        break;
    case 8:
        if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
            self->requestedViewCode = Obj_GetSelectedItemById(self->menuObjectId);
            switch (self->requestedViewCode) {
            case 3:
            case 5:
            case 6:
                if (chk(*(u32 *)self->selectedEntry, 8, 0x200)) {
                    if (Obj_IsCurrentById(self->menuObjectId) != 0) {
                        Obj_ClearCurrentById(self->menuObjectId);
                    }
                    HelpWindow_RequestClose();
                    return 0xc;
                }
                break;
            }
            Sound_PlayMenuEffect(10);
        }
        break;
    case 9:
        if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
            self->requestedViewCode = 0;
            if (!self->flags.unitCommandsCloseEnabled) {
                Sound_PlayMenuEffect(10);
            } else {
                Sound_PlayMenuEffect(4);
                Obj_RequestCloseById(self->menuObjectId);
                HelpWindow_RequestClose();
                self->flags.helpWindowShown = 0;
                if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
                    PartyMenu_ShowMessagePanel(self, 1);
                }
                if (Obj_IsCurrentById(self->menuObjectId) != 0) {
                    Obj_ClearCurrentById(self->menuObjectId);
                }
                if (PartyMenu_GetEntryMode() != 3 && PartyMenu_GetEntryMode() != 6) {
                    self->resumeTaskState = 0x35;
                    self->mapViewLayoutMode = 2;
                    return 7;
                }
            }
        }
        break;
    case 5:
        switch (self->requestedViewCode) {
        case 0:
            return 0x12;
        case 8:
        case 12:
            return 0x16;
        case 10:
        case 11:
            return 0x17;
        default:
            return 0xf;
        }
    }
    return 0xb;
}
