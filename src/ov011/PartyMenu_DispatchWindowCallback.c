#include "types.h"

typedef struct {
    u8 pad620[0x620];
    s32 f0 : 1;
    s32 f1 : 1;
} Q;

typedef struct Self Self;
struct Self {
    u8 pad0[0x7c];
    void *o;
    u32 w80;
    Q *q;
    u8 pad88[0x1e0 - 0x88];
    s32 (*f1e0)(Self *, s32);
    u8 pad1e4[0x1fc - 0x1e4];
    s8 b1fc;
};

extern void UiObj_SetHitTestEnabled(void *, s32);

s32 PartyMenu_DispatchWindowCallback(Self *self, s32 a) {
    if (self->f1e0 != 0) {
        self->b1fc = self->f1e0(self, a);
    }
    if (self->b1fc != 0) {
        if (self->b1fc == 6) {
            self->q->f0 = 0;
        }
        if (self->b1fc == 3) {
            self->q->f0 = 1;
        }
        UiObj_SetHitTestEnabled(self->o, 0);
    }
    return self->b1fc;
}
