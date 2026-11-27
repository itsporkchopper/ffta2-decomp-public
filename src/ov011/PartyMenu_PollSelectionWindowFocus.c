#include "types.h"

extern s32 PartyMenu_IsMapViewMoveDone(void *);
extern s32 Obj_IsCurrentById(void *);
extern void Obj_SetCurrentById(void *);

s32 PartyMenu_PollSelectionWindowFocus(u8 *self) {
    if (PartyMenu_IsMapViewMoveDone(*(void **)(self + 0x7c)) != 0) {
        if (Obj_IsCurrentById(*(void **)(self + 0x80)) == 0) {
            Obj_SetCurrentById(*(void **)(self + 0x80));
            return 1;
        }
    }
    return 4;
}
