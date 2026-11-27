#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u32 **obj;
    s32 h;
    s32 h84;
    u8 pad88[0x598 - 0x88];
    u8 st;
    u8 b599;
    u16 h59a;
    u32 w59c;
    s32 f0 : 1;
    s32 f1 : 1;
} Self;

extern s32 PartyMenu_CreateSelectionWindow(Self *);
extern s32 PartyMenu_PollSelectionWindowState(Self *);
extern s32 PartyMenu_BeginSelectionWindowExit(Self *);
extern s32 PartyMenu_ApplySelectedUnitSort(Self *);
extern s32 PartyMenu_PollSelectionWindowFocus(Self *);
extern s32 PartyMenu_PollUnitGridReorder(Self *);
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

s32 PartyMenu_HandleUnitSortAndReorderMessage(Self *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        self->obj = *(u32 ***)msg[1];
        self->st = 0;
        self->h59a = 1;
        self->f0 = 0;
        self->h = -1;
        break;
    case 3:
        self->h59a = 1;
        self->f0 = 0;
        self->st = 0;
        break;
    case 6:
        *(u32 *)((u8 *)self->obj + 0x620) &= ~2;
        break;
    case 8:
        switch (self->st) {
        case 0:
            self->st = PartyMenu_CreateSelectionWindow(self);
            break;
        case 1:
            self->st = PartyMenu_PollSelectionWindowState(self);
            break;
        case 7:
            if (self->obj[0][2] == 0x10) {
                if (Obj_IsCurrentById(self->h) == 0) {
                    Obj_SetCurrentById(self->h);
                }
                self->st = 1;
            }
            break;
        case 2:
            self->st = PartyMenu_BeginSelectionWindowExit(self);
            break;
        case 3:
            self->st = PartyMenu_ApplySelectedUnitSort(self);
            break;
        case 4:
            self->st = PartyMenu_PollSelectionWindowFocus(self);
            break;
        case 6:
            if (EventScript_IsMapViewMoveDone() != 0) {
                if (!self->f1) {
                    self->st = 0;
                } else {
                    UiTextPanel_Show(0, 0x26, 0x23de, 0);
                    MapCursor_SetMode(5);
                    MapCursor_SetSuspended(0);
                    self->st = 5;
                }
            }
            break;
        case 5:
            self->st = PartyMenu_PollUnitGridReorder(self);
            break;
        case 9:
            self->h84 = PartyMenu_CreateMessageWindow(0xcb76, &self->w59c, 0, 1, 0);
            Sound_PlayMenuEffect(0xb);
            self->st = 0xa;
            break;
        case 10:
            if (PartyMenu_PollWindowInput(&self->h84, &self->b599, 0, self->w59c) != 0) {
                if (self->b599 == 0) {
                    PartyMenu_RenumberUnitEntries(self->obj);
                }
                self->f0 = 0;
                self->st = 2;
            }
            break;
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
