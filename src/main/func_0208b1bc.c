#include "types.h"
typedef struct { u32 a, b, c; } C;
typedef struct { u8 pad[0xf4]; void *f; } S;
extern S *data_0212eea8;
extern s32 Map_IsTileDataReady(void);
extern C *func_0208b124(void *, u32, u32);
void func_0208b1bc(u32 x, u32 y, u32 m, s32 set)
{
    C *c;
    if (Map_IsTileDataReady() == 0) return;
    c = func_0208b124(data_0212eea8->f, x, y);
    if (c == 0) return;
    if (set != 0) {
        c->b |= m;
    } else {
        c->b &= ~m;
    }
}
