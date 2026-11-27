#include "types.h"

#pragma opt_propagation off
typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 w8;
} Ent;

typedef struct {
    u8 pad0[0x84];
    void *in;
    u8 pad88[0x218 - 0x88];
    Ent *tab;
} Self;

extern s32 PartyMenu_ProcessHelpWindowRequest(void *, s32, u16, s32, s32);

s32 PartyMenu_UpdateItemLearningHelp(Self *self, u32 *msg) {
    Ent *e = (Ent *)((u8 *)self->tab + 0x6a0) + (msg[2] + 1);
    s32 fl; fl = msg[1] == 0x8000 ? 0 : (e = e, 1);
    return PartyMenu_ProcessHelpWindowRequest(self->in, 0xd, e->h4, fl, 0);
}
