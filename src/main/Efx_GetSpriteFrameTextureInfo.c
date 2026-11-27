#include "types.h"
typedef struct { u8 p[0xb8]; u32 fb8, fbc; u8 fc0, fc1; u8 pc2[2]; u32 fc4; } E;
typedef struct { u8 p[0x18]; E **tab; } A;
typedef struct { u32 a, b; u8 c, d, e; } R;
void Efx_GetSpriteFrameTextureInfo(A *a, u8 *b, R *r) {
    E *e = a->tab[b[0x6d]];
    r->a = e->fb8;
    r->b = e->fbc;
    r->c = e->fc4;
    r->d = e->fc0;
    r->e = e->fc1;
}
