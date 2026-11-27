#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u32 **context;
    void *selectionObjectId;
    u8 pad84[0x500 - 0x84];
    u8 pad500[0x9a];
    u16 selectedChoiceId;
    u8 pad59c[4];
    u32 fl;
} PartyMenuSelectionWindowAccess;

extern s32 Obj_GetStateById(void *);
extern u32 Pad_GetRepeat(void);
extern s32 PartyMenu_PollUnitCycleInput(void *, u16);
extern s32 Obj_IsCurrentById(void *);
extern void Obj_ClearCurrentById(void *);
extern u16 Obj_GetSelectedItemById(void *);
extern void Sound_PlayMenuEffect(s32);
extern void Obj_RequestCloseById(void *);
extern void PartyMenu_MoveMapViewForLayout(void *, s32);
extern void Obj_DestroyById(void *);

s32 PartyMenu_PollSelectionWindowState(PartyMenuSelectionWindowAccess *self) {
    switch (Obj_GetStateById(self->selectionObjectId)) {
    case 3:
        if (PartyMenu_PollUnitCycleInput(self->context, Pad_GetRepeat() & 0x300) == 0x11) {
            self->context[0][2] = 0x15;
            if (Obj_IsCurrentById(self->selectionObjectId) != 0) {
                Obj_ClearCurrentById(self->selectionObjectId);
            }
            return 7;
        }
        break;
    case 7:
        self->selectedChoiceId = Obj_GetSelectedItemById(self->selectionObjectId);
        if (Obj_IsCurrentById(self->selectionObjectId) != 0) {
            Obj_ClearCurrentById(self->selectionObjectId);
        }
        if (self->selectedChoiceId != 0xe) {
            return 3;
        }
        self->fl |= 2;
        Sound_PlayMenuEffect(1);
        Obj_RequestCloseById(self->selectionObjectId);
        PartyMenu_MoveMapViewForLayout(self->context, 2);
        break;
    case 9:
        self->selectedChoiceId = 0;
        if (Obj_IsCurrentById(self->selectionObjectId) != 0) {
            Obj_ClearCurrentById(self->selectionObjectId);
        }
        Obj_RequestCloseById(self->selectionObjectId);
        break;
    case 5:
        Obj_DestroyById(&self->selectionObjectId);
        return self->selectedChoiceId != 0xe ? 2 : 6;
    }
    return 1;
}
