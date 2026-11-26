#include "types.h"

typedef struct {
    s32 windowId;
} PartyMenuWindowIdAccess;

extern s32 Obj_GetStateById(s32);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void Obj_RequestCloseById(s32);
extern u8 Obj_GetChoiceIndexById(s32);
extern void Obj_DestroyById(void *);

BOOL PartyMenu_PollWindowInput(PartyMenuWindowIdAccess *self, u8 *out, u32 flags, s32 choiceMode) {
    s32 pressedInputBits;
    switch (Obj_GetStateById(self->windowId)) {
    case 3:
        if (choiceMode != 0) break;
        if (flags & 4) break;
        pressedInputBits = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            pressedInputBits = 1;
        }
        if (pressedInputBits & 3) {
            Obj_RequestCloseById(self->windowId);
            if (out != 0) {
                *out = 3;
            }
        }
        break;
    case 7:
        if (choiceMode != 0 && out != 0) {
            *out = Obj_GetChoiceIndexById(self->windowId);
        }
        break;
    case 9:
        if (choiceMode != 0 && out != 0) {
            *out = 0xff;
        }
        break;
    case 5:
        Obj_DestroyById(self);
        break;
    case 6:
        return 1;
    }
    return 0;
}
