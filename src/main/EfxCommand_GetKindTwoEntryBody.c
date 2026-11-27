#include "types.h"

typedef struct { u8 pad[0x11]; u8 k; } N;
extern void EfxCommand_GetEntryBody(N *);

u8 *EfxCommand_GetKindTwoEntryBody(N *n) {
    s32 o;
    EfxCommand_GetEntryBody(n);
    o = (n->k - 3) * 0x34 + 0x354;
    return (u8 *)n + o;
}
