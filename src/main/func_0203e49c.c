#include "types.h"

extern s32 func_0208364c(u32 a, u32 b, u32 c, u32 d);

typedef struct {
    u8 pad[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad2[0x36 - 0x1c];
    u16 f36;
} S;

u32 func_0203e49c(S *s)
{
    if (s->f14 == 0) {
        return 0;
    }
    if (func_0208364c(0, s->f10, s->f14, s->f18) != 0) {
        return 1;
    }
    s->f36 |= 0x10;
    return 0;
}
