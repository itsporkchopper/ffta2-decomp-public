#include "types.h"

typedef struct {
    u8 pad0[0xd0];
    s32 wd0;
    u8 padd4[0x5f0 - 0xd4];
    u16 h5f0;
    u8 pad5f2[0x60a - 0x5f2];
    u8 b60a;
    u8 b60b;
    u8 b60c;
    u8 pad60d[0x620 - 0x60d];
    s32 pad620 : 9;
    s32 f9 : 1;
} Self;

extern s32 Obj_GetStateById(s32);
extern u16 Obj_GetChoiceIndexById(s32);
extern void Obj_RequestCloseById(s32);
extern void Sound_PlayMenuEffect(s32);
extern void Obj_DestroyById(void *);
extern void MapCursor_SetSuspended(s32);

s32 PartyMenu_PollChoiceTaskState(Self *self) {
    switch (Obj_GetStateById(self->wd0)) {
    case 7:
        self->h5f0 = Obj_GetChoiceIndexById(self->wd0);
        Obj_RequestCloseById(self->wd0);
        break;
    case 9:
        self->h5f0 = 0xff;
        if (self->f9) {
            self->h5f0 = 0;
        }
        Obj_RequestCloseById(self->wd0);
        break;
    case 2:
        Sound_PlayMenuEffect(0xb);
        break;
    case 5:
        Obj_DestroyById(&self->wd0);
        break;
    case 6:
        if (self->b60a == 0x35) {
            MapCursor_SetSuspended(0);
        }
        if (self->h5f0 == 0) {
            return self->b60a;
        }
        if (self->h5f0 == 2) {
            return self->b60c;
        }
        MapCursor_SetSuspended(0);
        return self->b60b;
    }
    return 0x18;
}
