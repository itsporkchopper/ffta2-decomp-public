#include "types.h"
typedef struct {
    u8 pad0[0x218]; u16 f218; u8 pad1[2]; void *f21c;
    u8 pad2[0xa4]; s32 f2c4; u32 f2c8; u32 f2cc; u8 pad3[0xc]; u32 d[1];
} S;
extern void func_0203c0d8(void);
void func_0203a788(S *s, s32 a, u32 n, void *cb) {
    u32 *p = s->d;
    s->f2c4 = a;
    s->f2cc = (u32)p;
    s->f2c8 = (u32)(p + n);
    s->f218 = n;
    if (cb == 0) cb = (void *)func_0203c0d8;
    s->f21c = cb;
}
