#include "types.h"

typedef struct O O;
struct O {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    O *p7c;
};

typedef struct {
    u8 pad620[0x620];
    s32 f0 : 1;
    s32 f1 : 1;
} Q;

typedef struct Self Self;
struct Self {
    u8 pad0[0x7c];
    O *o;
    u32 w80;
    Q *q;
    u8 pad88[0x1dc - 0x88];
    void (*f1dc)(Self *);
};

extern void func_020b18dc(void *, s32);
extern void UiElements_RebuildTextBuffers(void *);
extern s32 PartyMenu_FreeWindowStorage(Self *);

void PartyMenu_CleanupConfiguredWindow(Self *self) {
    if (self->o != 0) {
        O *p = self->o ? self->o->p7c : 0;
        if (p != 0) {
            func_020b18dc(p->x24, 0);
        }
        p = self->o ? self->o->p7c : 0;
        if (p != 0) {
            UiElements_RebuildTextBuffers(p->x24);
        }
    }
    if (self->f1dc != 0) {
        self->f1dc(self);
    }
    PartyMenu_FreeWindowStorage(self);
    self->q->f1 = 0;
}
