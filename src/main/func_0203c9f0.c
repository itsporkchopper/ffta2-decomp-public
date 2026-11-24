#include "types.h"
typedef struct {
    u8 pad[0x3dd4];
    u32 f3dd4; u32 (*f3dd8)(u32);
} C;
typedef struct { u16 a; u16 b; u8 d[1]; } Q;
extern void MI_UncompressLZ8(void *d, u32 n);
void func_0203c9f0(C *p, Q *q)
{
    p->f3dd4 = p->f3dd8(q->a);
    MI_UncompressLZ8(q->d, p->f3dd4);
}
