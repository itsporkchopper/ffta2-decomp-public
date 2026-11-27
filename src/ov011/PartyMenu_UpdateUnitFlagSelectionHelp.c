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
    u32 w0;
    u16 h4;
    u16 h6;
} Ent;

typedef struct {
    u8 pad0[0x7c];
    Rec *rec;
    u8 pad80[4];
    void *in;
    u8 pad88[0x218 - 0x88];
    Ent *tab;
} Self;

extern s32 PartyMenu_ProcessHelpWindowRequest(void *, u16, s32, s32, s32);

s32 PartyMenu_UpdateUnitFlagSelectionHelp(Self *self, u32 *msg) {
    s32 f = 1;
    Rec *r = self->rec;
    s32 idx;
    Ent *e;
    if (r == 0) {
        idx = 0;
    } else {
        idx = r->h9e * (r->ha6 + r->ha4) + (r->ha8 + r->ha2);
    }
    e = self->tab + idx;
    if (msg[1] != 0x8003) {
        f = 0;
    }
    return PartyMenu_ProcessHelpWindowRequest(self->in, e->h4, 0, f, 0);
}
