#include "types.h"

typedef struct CB {
    u8 pad[0xc];
    void (*f)(s32);
} CB;

typedef struct G {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x380];
    u8 *f484;
    u8 pad488[0x144];
    u8 f5cc[8];
} G;

extern G *data_ov006_02136200;
extern u8 *func_020e89a0(void);
extern s32 func_020e8a70(s32);
extern u8 *func_0201f134(s32, s32, s32, s32);
extern void func_0201f188(void *);
extern s32 func_020a506c(void *, u32);
extern s32 func_020a5178(void);
extern void func_02085c0c(void *, void *, s32, s32, s32, s32, s32);
extern void func_02011e04(void *, void *, s32);

#pragma opt_strength_reduction off
void func_ov006_02134d80(CB *a)
{
    u8 tmp[0x80];
    s32 i;
    s32 r;
    s32 j;
    u8 *p;
    u8 *buf;
    p = func_020e89a0();
    if (func_020e8a70(data_ov006_02136200->f100) == 0) return;
    buf = func_0201f134(6, 0x200, 3, 1);
    j = 0;
    i = 0;
    goto cond;
body:
    {
        s32 v = ((s8 *)(p + data_ov006_02136200->f100 * 5 + 0x74))[i];
        if (v == 0) goto done;
        r = func_020a506c(tmp, ((u16 *)p)[v + 0x16]);
    w:
        if (func_020a5178() == 0) { a->f(1); goto w; }
        data_ov006_02136200->f5cc[j] = r + 13;
        r = 0;
        func_02085c0c(buf + j * 0x80, tmp, r, 3, 16, 16, r);
        j++;
        i++;
    }
cond:
    if (i < 5) goto body;
done:
    func_02011e04(data_ov006_02136200->f484 + 0x6000, buf, 0x200);
    func_0201f188(buf);
}
#pragma opt_strength_reduction reset
