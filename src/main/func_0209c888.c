#include "types.h"
typedef struct { void *f0; u32 f4; u32 f8; u32 fc; u32 f10; u8 *f14; } S;
typedef s32 (*Fn)(S *);
extern const u32 data_0211a340[][2];
extern const u32 data_0211a33c[][2];
void func_0209c888(S *s)
{
    u32 id;
    s32 r;
    do {
        u8 *q = s->f14 + s->f10;
        id = (u16)(s->f14[s->f10] | (q[1] << 8));
        r = ((Fn)data_0211a340[id][0])(s);
        s->f10 += data_0211a33c[id][0];
    } while (r == 0x10);
}
