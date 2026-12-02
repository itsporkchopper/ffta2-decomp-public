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
    void *context;
    u8 pad88[0x218 - 0x88];
    Ent *rowStorage;
} PartyMenuWindowPrefixView;

extern s32 PartyMenu_ProcessHelpWindowRequest(void *, s32, u16, s32, s32);

s32 PartyMenu_UpdateItemLearningHelp(PartyMenuWindowPrefixView *self, u32 *msg) {
    Ent *rowEntry = (Ent *)((u8 *)self->rowStorage + 0x6a0) + (msg[2] + 1);
    s32 requestHelp; requestHelp = msg[1] == 0x8000 ? 0 : (rowEntry = rowEntry, 1);
    return PartyMenu_ProcessHelpWindowRequest(self->context, 0xd, rowEntry->h4, requestHelp, 0);
}
