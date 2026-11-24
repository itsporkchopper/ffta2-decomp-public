#include "types.h"

typedef struct {
    s32 w0;
} Self;

extern s32 Obj_GetStateById(s32);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void Obj_RequestCloseById(s32);
extern u8 Obj_GetChoiceIndexById(s32);
extern void Obj_DestroyById(void *);

BOOL PartyMenu_PollWindowInput(Self *self, u8 *out, u32 flags, s32 c) {
    s32 r;
    switch (Obj_GetStateById(self->w0)) {
    case 3:
        if (c != 0) break;
        if (flags & 4) break;
        r = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            r = 1;
        }
        if (r & 3) {
            Obj_RequestCloseById(self->w0);
            if (out != 0) {
                *out = 3;
            }
        }
        break;
    case 7:
        if (c != 0 && out != 0) {
            *out = Obj_GetChoiceIndexById(self->w0);
        }
        break;
    case 9:
        if (c != 0 && out != 0) {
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
