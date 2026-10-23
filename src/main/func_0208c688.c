#include "types.h"
typedef struct { u8 p[0xac]; s32 fac; u8 b0, b1, b2; } S;
typedef struct { u8 p[0x24]; s32 f24, f28, f2c; u16 h30; } M;
extern void func_02000d4c(void);
extern void func_02000dac(void *, s32, s32, s32);
extern u16 func_020d7034(void *);
void func_0208c688(M *m, S *s)
{
    func_02000d4c();
    func_02000dac(m, 0x1000, 0x1000, 0x80000);
    m->f24 = 0;
    m->f28 = 0;
    m->f2c = 0;
    if (s->fac == 0) {
        m->h30 = func_020d7034(&s->b0);
        return;
    }
    m->h30 = s->b0 | (s->b1 << 5) | (s->b2 << 10);
}
