#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*cb)(int); } A;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; s32 f10; s32 f14; } S;
typedef struct { u32 pad[2]; S *s; void (*cb)(int); } B;

#pragma opt_propagation off
extern int func_020e7c90(s16, s16, s32);
extern int func_020e7d08(int);
extern void func_020e7dac(int);
extern void func_020e7df4(int);

void func_ov004_0213a350(B *arg)
{
    S *s = arg->s;
    int h;
    int i;

    {
    s32 k;
    s32 a;
    s32 b;
    s32 x;
    k = 0x1a;
    b = s->f8;
    x = (b == 3) ? 0x18 : 0x20;
    a = s->f4;
    h = func_020e7c90(x + ((u32)(a + 1) << 31 >> 28), a * k + 0x34, b);}
    for (;;) {
        if (func_020e7d08(h) == 1) break;
        if (s->f14 != 0) break;
        arg->cb(1);
    }
    if (*(s32 *)(data_ov004_0213e0c8.p + 0x9f0) == 0) {
        i = 0;
        goto cond;
body:
        if (s->f14 != 0) goto out;
        arg->cb(1);
        i++;
cond:
        if (i < s->fc) goto body;
out:
        func_020e7dac(h);
        for (;;) {
            if (func_020e7d08(h) == 1) break;
            if (s->f14 != 0) break;
            arg->cb(1);
        }
    }
    func_020e7df4(h);
    s->f0 = 0;
}
