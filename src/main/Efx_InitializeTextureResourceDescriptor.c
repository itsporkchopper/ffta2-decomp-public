#include "types.h"

typedef struct { s16 id; s8 a; s8 b; } K;
typedef struct {
    u32 f0, f4, f8;
    s16 id; s8 a; s8 b;
    u8 pad[0xa3 - 0x10];
    u8 fl;
    u8 pad2[0xb0 - 0xa4];
    u32 b0, b4, b8, bc;
} N;
extern void Efx_ReleaseTextureResourcePayload(N *);

void Efx_InitializeTextureResourceDescriptor(N *n, K *k) {
    n->f0 = 0;
    n->f4 = 0;
    n->f8 = 0;
    n->id = k->id;
    n->a = k->a;
    n->b = k->b;
    n->b0 = 0;
    n->b8 = -1;
    n->b4 = 0;
    n->bc = -1;
    n->fl &= ~1;
    Efx_ReleaseTextureResourcePayload(n);
}
