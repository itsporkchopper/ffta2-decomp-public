#include "types.h"

typedef struct { s16 id; s8 a; s8 b; } K;
typedef struct {
    u32 f0, f4, f8;
    s16 id; s8 a; s8 b;
    u16 n10, n12, n14;
    u16 fl : 1;
    u32 p18;
} N;
extern void Efx_ClearSpriteSequenceResourcePayload(N *);

void Efx_InitializeSpriteSequenceResourceDescriptor(N *n, K *k) {
    n->f0 = 0;
    n->f4 = 0;
    n->f8 = 0;
    n->id = k->id;
    n->a = k->a;
    n->b = k->b;
    n->p18 = 0;
    n->fl = 0;
    Efx_ClearSpriteSequenceResourcePayload(n);
}
