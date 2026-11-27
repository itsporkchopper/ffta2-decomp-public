#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} Rec;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} Msg;

extern void PartyMenu_ApplyAbilityCategoryClear(void *, Msg *);

s32 PartyMenu_ProcessAbilityCategoryClearConfirmation(u8 *self, s32 a) {
    Msg m;
    Rec *r;
    s32 idx;
    if (a != 0) {
        return 0;
    }
    m.w4 = 0x8005;
    r = *(Rec **)(self + 0x7c);
    if (r == 0) {
        idx = 0;
    } else {
        idx = r->h9e * (r->ha6 + r->ha4) + (r->ha8 + r->ha2);
    }
    m.w8 = idx;
    PartyMenu_ApplyAbilityCategoryClear(self, &m);
    return 0;
}
