#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u32 **obj;
    s32 selectionWindowId;
    s32 messageWindowId;
    u8 pad88[0x598 - 0x88];
    u8 state;
    u8 confirmChoice;
    u16 h59a;
    u32 w59c;
    s32 f0 : 1;
    s32 f1 : 1;
} PartyMenuSortReorderWindowView;

extern s32 PartyMenu_CreateSelectionWindow(PartyMenuSortReorderWindowView *);
extern s32 PartyMenu_PollSelectionWindowState(PartyMenuSortReorderWindowView *);
extern s32 PartyMenu_BeginSelectionWindowExit(PartyMenuSortReorderWindowView *);
extern s32 PartyMenu_ApplySelectedUnitSort(PartyMenuSortReorderWindowView *);
extern s32 PartyMenu_PollSelectionWindowFocus(PartyMenuSortReorderWindowView *);
extern s32 PartyMenu_PollUnitGridReorder(PartyMenuSortReorderWindowView *);
extern s32 Obj_IsCurrentById(s32);
extern void Obj_SetCurrentById(s32);
extern s32 EventScript_IsMapViewMoveDone(void);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetSuspended(s32);
extern s32 PartyMenu_CreateMessageWindow(s32, void *, s32, s32, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, s32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void PartyMenu_RenumberUnitEntries(void *);
extern s32 Stub_ReturnZero(void *, s32);

s32 PartyMenu_HandleUnitSortAndReorderMessage(PartyMenuSortReorderWindowView *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        self->obj = *(u32 ***)msg[1];
        self->state = 0;
        self->h59a = 1;
        self->f0 = 0;
        self->selectionWindowId = -1;
        break;
    case 3:
        self->h59a = 1;
        self->f0 = 0;
        self->state = 0;
        break;
    case 6:
        *(u32 *)((u8 *)self->obj + 0x620) &= ~2;
        break;
    case 8:
        switch (self->state) {
        case 0:
            self->state = PartyMenu_CreateSelectionWindow(self);
            break;
        case 1:
            self->state = PartyMenu_PollSelectionWindowState(self);
            break;
        case 7:
            if (self->obj[0][2] == 0x10) {
                if (Obj_IsCurrentById(self->selectionWindowId) == 0) {
                    Obj_SetCurrentById(self->selectionWindowId);
                }
                self->state = 1;
            }
            break;
        case 2:
            self->state = PartyMenu_BeginSelectionWindowExit(self);
            break;
        case 3:
            self->state = PartyMenu_ApplySelectedUnitSort(self);
            break;
        case 4:
            self->state = PartyMenu_PollSelectionWindowFocus(self);
            break;
        case 6:
            if (EventScript_IsMapViewMoveDone() != 0) {
                if (!self->f1) {
                    self->state = 0;
                } else {
                    UiTextPanel_Show(0, 0x26, 0x23de, 0);
                    MapCursor_SetMode(5);
                    MapCursor_SetSuspended(0);
                    self->state = 5;
                }
            }
            break;
        case 5:
            self->state = PartyMenu_PollUnitGridReorder(self);
            break;
        case 9:
            self->messageWindowId = PartyMenu_CreateMessageWindow(0xcb76, &self->w59c, 0, 1, 0);
            Sound_PlayMenuEffect(0xb);
            self->state = 0xa;
            break;
        case 10:
            if (PartyMenu_PollWindowInput(&self->messageWindowId, &self->confirmChoice, 0, self->w59c) != 0) {
                if (self->confirmChoice == 0) {
                    PartyMenu_RenumberUnitEntries(self->obj);
                }
                self->f0 = 0;
                self->state = 2;
            }
            break;
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
