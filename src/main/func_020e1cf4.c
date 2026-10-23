#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u8 p0[0x78];
    u32 f78;
    u8 p1[0x27];
    u8 fa3;
    s32 fa4;
    u32 fa8;
    u8 pac[0x24];
    u8 fd0;
    u8 pd1;
    u16 fd2[1];
    u8 pd4[0x20];
    s32 ff4;
} O;

typedef struct {
    u8 n;
    u8 pad[3];
    u32 a[0x100];
    u8 rest[0x10c];
} Buf;

extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020850f8(u16 a, u32 *b, void *c);
extern s32 func_02054ea4(void *a, void *b);
extern void func_0205370c(void);
extern void func_020b25c8(void *o);

void func_020e1cf4(O *o)
{
    Buf s;
    s32 i;
    func_02009594(&s, 0, 0x510);
    s.n = o->fd0;
    i = 0;
    goto cond;
body:
    func_020850f8(o->fd2[i], &s.a[i], s.rest);
    i++;
cond:
    if (i < o->fd0) {
        goto body;
    }
    o->ff4 = func_02054ea4(o->pac, &s);
    func_0205370c();
    o->fa3 = 1;
    o->fa4 = 0;
    o->fa8 &= ~0x40;
    if (o != 0) {
        o->f78 &= ~0x80;
    }
    func_020b25c8(o);
}
