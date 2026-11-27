#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} Map;

typedef struct {
    u8 pad0[0x7c];
    Map *map;
} Self;

typedef struct {
    u32 w0;
    u32 w4;
    s32 w8;
} Arg;

extern void PartyMenu_ApplyAbilitySlotSelection(Self *, Arg *);

s32 PartyMenu_ProcessAbilitySlotConfirmation(Self *self, s32 flag) {
    Arg a;
    Map *m;
    s32 v;
    if (flag != 0) {
        return 0;
    }
    a.w4 = 0x8001;
    m = self->map;
    if (m != 0) {
        v = m->h9e * (m->ha6 + m->ha4) + (m->ha8 + m->ha2);
    } else {
        v = 0;
    }
    a.w8 = v;
    PartyMenu_ApplyAbilitySlotSelection(self, &a);
    return 1;
}
