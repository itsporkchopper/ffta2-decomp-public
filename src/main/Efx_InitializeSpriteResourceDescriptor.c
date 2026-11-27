#include "types.h"
typedef struct { s16 a; s8 b; s8 c; } In;
typedef struct {
    u32 f0, f4, f8; s16 fc; s8 fe; s8 ff; u32 f10, f14, f18; u8 pad[0x24-0x1c];
    s16 f24;
} Out;
extern void Efx_ReleaseSpriteResourcePayload();
void Efx_InitializeSpriteResourceDescriptor(Out *o, In *i) {
    o->f0 = 0; o->f4 = 0; o->f8 = 0;
    o->fc = i->a; o->fe = i->b; o->ff = i->c;
    o->f10 = 0; o->f14 = 0; o->f18 = 0;
    o->f24 &= ~1;
    Efx_ReleaseSpriteResourcePayload(o);
}
