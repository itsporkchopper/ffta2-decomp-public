#include "party_menu.h"

extern s32 Obj_GetStateById(s32);
extern u16 Obj_GetChoiceIndexById(s32);
extern void Obj_RequestCloseById(s32);
extern void Sound_PlayMenuEffect(s32);
extern void Obj_DestroyById(void *);
extern void MapCursor_SetSuspended(s32);

s32 PartyMenu_PollChoiceTaskState(PartyMenuContext *self) {
    switch (Obj_GetStateById(self->messageWindowId)) {
    case 7:
        self->selectedChoiceIndex = Obj_GetChoiceIndexById(self->messageWindowId);
        Obj_RequestCloseById(self->messageWindowId);
        break;
    case 9:
        self->selectedChoiceIndex = 0xff;
        if (self->flags.unk_620_9) {
            self->selectedChoiceIndex = 0;
        }
        Obj_RequestCloseById(self->messageWindowId);
        break;
    case 2:
        Sound_PlayMenuEffect(0xb);
        break;
    case 5:
        Obj_DestroyById(&self->messageWindowId);
        break;
    case 6:
        if (self->firstChoiceTaskState == 0x35) {
            MapCursor_SetSuspended(0);
        }
        if (self->selectedChoiceIndex == 0) {
            return self->firstChoiceTaskState;
        }
        if (self->selectedChoiceIndex == 2) {
            return self->thirdChoiceTaskState;
        }
        MapCursor_SetSuspended(0);
        return self->otherChoiceTaskState;
    }
    return 0x18;
}
