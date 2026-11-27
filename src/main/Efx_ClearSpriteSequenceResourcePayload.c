#include "types.h"

typedef struct {
    u8 pad[0x10];
    u16 n10, n12, n14;
    u16 fl : 1;
    u32 p18;
} N;
extern void Mem_FreeAny(u32);

void Efx_ClearSpriteSequenceResourcePayload(N *n) {
    if (n->fl == 0 && n->p18 != 0) Mem_FreeAny(n->p18);
    n->p18 = 0;
    n->n10 = 0;
    n->n12 = 0;
    n->n14 = 0;
    n->fl = 0;
}
