#include "types.h"
typedef struct {
    u8 pad[0x3dd8];
    s32 (*f3dd8)(s32);
    s32 (*f3ddc)(s32);
} C;
s32 SpriteResource_AllocBuffer(C *c, s32 n)
{
    s32 r = c->f3dd8(n);
    if (r != 0) return r;
    return c->f3ddc(n);
}
