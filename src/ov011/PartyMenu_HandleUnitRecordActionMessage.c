#include "types.h"

typedef struct {
    s32 messageLoadRequested : 1;
    s32 repeatRosterCopy : 1;
} PartyMenuRecordActionFlags;

typedef struct {
    u8 pad0[0x7c];
    u8 *context;
    void *messageObjectId;
    u32 messageGroupId;
    u32 a88;
    u16 actionRequestCode;
    u16 resultMessageId;
    u16 assignedEntryId;
    u8 phase;
    u8 pad93;
    PartyMenuRecordActionFlags fl;
} PartyMenuRecordActionWindowAccess;

typedef struct {
    u8 pad[0x6c];
    void **selectedEntry;
} PartyMenuRecordActionContextAccess;

extern s32 Unit_GetProperty(void *, s32);
extern void SystemData_LoadTable(s32, s32);
extern s32 SystemData_PollLoads(void);
extern u32 MenuWidget_GetEntryGroupRepresentativeId(u32 entryId);
extern void MenuWidget_ClearEntryGroupMappingsAndResetCountdownThunk(u32 entryId);
extern void SystemData_FreeTable(s32);
extern void PartyMenu_SetAllEntrySpritesWhiteColor(void *);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetSuspended(s32);
extern void PartyMenu_MoveMapViewForLayout(void *, s32);
extern void UiWindow_HideSharedMessageWindow(s32);
extern s32 EventScript_IsMapViewMoveDone(void);
extern s32 UiWindow_GetSharedMessageWindowState(s32);
extern s32 MsgGroup_GetLoadState(u32);
extern void Msg_LoadGroup(u32, u32, s32);
extern void *Unit_GetFaceTextureId(void *);
extern void EventScript_EnsureChoiceFaceTexture(void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetDataProperty(void *, s32);
extern u32 Rand_NextU32(s32);
extern void Msg_CopyRecord(u16, void *);
extern void *Obj_CreateSideSlidingMessageWindow(void *, void *);
extern s32 Obj_GetStateById(void *);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void PartyMenu_RemoveSelectedUnitEntryAndClearRecord(void *);
extern s32 PartyMenu_RestoreUnitGridAfterRecordAction(void *);
extern void *PartyMenu_CreateMessageWindow(s32, s32, s32, s32, s32);
extern s32 PartyMenu_PollWindowInput(void *, s32, s32, s32);
extern s32 PartyMenu_TryShowUnitMessageWindow(void *);
extern s32 PartyMenu_CopySelectedUnitToRoster(void *);
extern void MsgGroup_Unload(s32);
extern void UiObj_HideTree(void *);
extern s32 Stub_ReturnZero(void *, s32);

static inline s32 chk(void *unit) {
    return (Unit_GetProperty(unit, 8) & 0x200) != 0;
}

s32 PartyMenu_HandleUnitRecordActionMessage(PartyMenuRecordActionWindowAccess *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        self->context = *(u8 **)msg[1];
        self->messageGroupId = 0x30;
        self->a88 = 7;
        break;
    case 3:
        self->fl.repeatRosterCopy = 0;
        self->assignedEntryId = 0;
        if (self->actionRequestCode == 8 || self->actionRequestCode == 0xc) {
            if (!chk(*((PartyMenuRecordActionContextAccess *)self->context)->selectedEntry)) {
                self->phase = 0;
            } else {
                self->assignedEntryId = Unit_GetProperty(*((PartyMenuRecordActionContextAccess *)self->context)->selectedEntry, 0x12);
                self->phase = 0x12;
            }
        } else {
            self->phase = 0xc;
        }
        break;
    case 6:
        *(u16 *)(self->context + 0x5ee) = self->actionRequestCode;
        *(u32 *)(self->context + 0x620) &= ~2;
        break;
    case 8:
        switch (self->phase) {
        case 18:
            SystemData_LoadTable(0xb, 5);
            self->phase = 0x13;
            break;
        case 19:
            if (SystemData_PollLoads() != 0) {
                MenuWidget_ClearEntryGroupMappingsAndResetCountdownThunk(
                    MenuWidget_GetEntryGroupRepresentativeId(self->assignedEntryId));
                SystemData_FreeTable(0xb);
                PartyMenu_SetAllEntrySpritesWhiteColor(self->context);
                self->phase = 0;
            }
            break;
        case 0:
            MapCursor_SetMode(0);
            MapCursor_SetSuspended(1);
            PartyMenu_MoveMapViewForLayout(self->context, 0);
            UiWindow_HideSharedMessageWindow(0);
            self->phase = 1;
            break;
        case 1:
            if (EventScript_IsMapViewMoveDone() != 0) {
                if (UiWindow_GetSharedMessageWindowState(0) == 0) {
                    self->phase = 2;
                }
            }
            break;
        case 2:
            if (MsgGroup_GetLoadState(self->messageGroupId) == 0) {
                Msg_LoadGroup(self->a88, self->messageGroupId, 1);
                self->fl.messageLoadRequested = 1;
            }
            EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(*((PartyMenuRecordActionContextAccess *)self->context)->selectedEntry), 0);
            self->phase = 3;
            break;
        case 3:
            if (UiResource_AreLoadsComplete() != 0) {
                if (MsgGroup_GetLoadState(self->messageGroupId) == 2) {
                    self->phase = 4;
                }
            }
            break;
        case 4: {
            u32 windowParameters[6];
            u32 messageRecord[4];
            u8 r4;
            u32 randomValue;
            MI_CpuFill8(windowParameters, 0, 0x18);
            windowParameters[3] = 0;
            MI_CpuFill8(messageRecord, 0, 0x10);
            windowParameters[0] = 2;
            windowParameters[2] = 1;
            r4 = Unit_GetDataProperty(*((PartyMenuRecordActionContextAccess *)self->context)->selectedEntry, 0xb5);
            randomValue = Rand_NextU32(0);
            Msg_CopyRecord((u16)(0xbb80 + (u8)(r4 + (u8)(randomValue % 3))), messageRecord);
            self->messageObjectId = Obj_CreateSideSlidingMessageWindow(windowParameters, messageRecord);
            self->phase = 5;
            break;
        }
        case 5:
            switch (Obj_GetStateById(self->messageObjectId)) {
            case 6:
                EventScript_ReleaseChoiceFaceTexture();
                self->phase = 6;
                break;
            case 7:
                break;
            }
            break;
        case 6:
            PartyMenu_RemoveSelectedUnitEntryAndClearRecord(self->context);
            if (self->actionRequestCode == 0xc) {
                self->fl.repeatRosterCopy = 1;
            }
            self->phase = 7;
            break;
        case 7:
            if (PartyMenu_RestoreUnitGridAfterRecordAction(self->context) != 0) {
                if (self->assignedEntryId != 0) {
                    self->phase = 8;
                } else {
                    self->phase = 0xa;
                }
            }
            break;
        case 8:
            self->messageObjectId = PartyMenu_CreateMessageWindow(0xcb97, 0, 0, 0, 0);
            self->phase = 9;
            break;
        case 9:
            if (PartyMenu_PollWindowInput(&self->messageObjectId, 0, 0, 0) != 0) {
                self->phase = 0xa;
            }
            break;
        case 10:
            PartyMenu_MoveMapViewForLayout(self->context, 1);
            self->phase = 0xb;
            break;
        case 11:
            if (EventScript_IsMapViewMoveDone() != 0) {
                if (PartyMenu_TryShowUnitMessageWindow(*((PartyMenuRecordActionContextAccess *)self->context)->selectedEntry) != 0) {
                    MapCursor_SetMode(4);
                    if (!self->fl.repeatRosterCopy) {
                        MapCursor_SetSuspended(0);
                    }
                    self->phase = 0x10;
                }
            }
            break;
        case 12: {
            s32 copyResult = PartyMenu_CopySelectedUnitToRoster(self->context);
            if (copyResult != 0) {
                self->resultMessageId = (copyResult == 1) ? 0xcb9d : 0xcb7c;
                self->phase = 0xe;
                self->actionRequestCode = 0xc;
                self->fl.repeatRosterCopy = 0;
            } else {
                self->phase = 0xd;
            }
            break;
        }
        case 13:
            self->resultMessageId = 0xcb7d;
            self->actionRequestCode = 0xa;
            self->phase = 0xe;
            self->fl.repeatRosterCopy = 0;
            break;
        case 14:
            self->messageObjectId = PartyMenu_CreateMessageWindow(self->resultMessageId, 0, 0, 0, 0);
            self->phase = 0xf;
            break;
        case 15:
            if (PartyMenu_PollWindowInput(&self->messageObjectId, 0, 0, 0) != 0) {
                self->phase = 0x10;
            }
            break;
        case 16:
            if (self->fl.messageLoadRequested) {
                MsgGroup_Unload(0x30);
                self->fl.messageLoadRequested = 0;
            }
            self->phase = 0x11;
            break;
        case 17:
            if (MsgGroup_GetLoadState(self->messageGroupId) == 0) {
                if (self->fl.repeatRosterCopy) {
                    self->phase = 0xc;
                } else {
                    UiObj_HideTree(self);
                    self->phase = 0x14;
                }
            }
            break;
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
