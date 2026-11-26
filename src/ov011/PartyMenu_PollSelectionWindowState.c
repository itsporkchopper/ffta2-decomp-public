#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u32 **obj;
    void *h;
    u8 pad84[0x500 - 0x84];
    u8 pad500[0x9a];
    u16 h59a;
    u8 pad59c[4];
    u32 fl;
} Self;

extern s32 Obj_GetStateById(void *);
extern u32 Pad_GetRepeat(void);
extern s32 PartyMenu_PollUnitCycleInput(void *, u16);
extern s32 Obj_IsCurrentById(void *);
extern void Obj_ClearCurrentById(void *);
extern u16 Obj_GetSelectedItemById(void *);
extern void Sound_PlayMenuEffect(s32);
extern void Obj_RequestCloseById(void *);
extern void func_ov011_0213fd48(void *, s32);
extern void Obj_DestroyById(void *);

s32 PartyMenu_PollSelectionWindowState(Self *self) {
    switch (Obj_GetStateById(self->h)) {
    case 3:
        if (PartyMenu_PollUnitCycleInput(self->obj, Pad_GetRepeat() & 0x300) == 0x11) {
            self->obj[0][2] = 0x15;
            if (Obj_IsCurrentById(self->h) != 0) {
                Obj_ClearCurrentById(self->h);
            }
            return 7;
        }
        break;
    case 7:
        self->h59a = Obj_GetSelectedItemById(self->h);
        if (Obj_IsCurrentById(self->h) != 0) {
            Obj_ClearCurrentById(self->h);
        }
        if (self->h59a != 0xe) {
            return 3;
        }
        self->fl |= 2;
        Sound_PlayMenuEffect(1);
        Obj_RequestCloseById(self->h);
        func_ov011_0213fd48(self->obj, 2);
        break;
    case 9:
        self->h59a = 0;
        if (Obj_IsCurrentById(self->h) != 0) {
            Obj_ClearCurrentById(self->h);
        }
        Obj_RequestCloseById(self->h);
        break;
    case 5:
        Obj_DestroyById(&self->h);
        return self->h59a != 0xe ? 2 : 6;
    }
    return 1;
}
