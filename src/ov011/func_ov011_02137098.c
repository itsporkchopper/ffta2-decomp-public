#include "types.h"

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

extern s32 func_ov011_0213dcd8(void *, s32, u16, s32, s32);

s32 func_ov011_02137098(Self *self, u32 *msg) {
    Ent *e = (Ent *)((u8 *)self->tab + 0x6a0) + (msg[2] + 1);
    return func_ov011_0213dcd8(self->in, 0xd, e->h4, msg[1] == 0x8000 ? 0 : 1, 0);
}
