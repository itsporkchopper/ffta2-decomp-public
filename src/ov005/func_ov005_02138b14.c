#include "types.h"
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern u8 *data_ov005_02138dc0;
extern const u8 data_0211e1ec[];
extern u8 *func_020e89a0(void);
extern s32 func_ov005_021335f8(void);
extern u8 *func_0201f134(s32, s32, s32, s32);
extern s32 func_020a506c(u8 *, s32);
extern s32 func_020a5178(void);
extern void func_02085c0c(u8 *, u8 *, s32, s32, s32, s32, s32);
extern void func_020a512c(s32);
extern u32 func_020a5278(const u8 *, s32, s32);
extern s32 func_020a3ef4(void);
extern void func_020a5000(s32);
extern void func_02011e04(u8 *, u8 *, s32);
extern void func_0201f188(u8 *);

#pragma opt_strength_reduction off
void func_ov005_02138b14(O *obj)
{
    u8 tmp[0x80];
    s32 i;
    s32 r;
    s32 n;
    u8 *p8 = func_020e89a0();
    u8 *buf;

    if (!func_ov005_021335f8()) return;
    buf = func_0201f134(6, 0x200, 3, 1);
    n = 0;
    i = n;
    goto cond;
body:
    {
        u8 *q = p8 + *(s32 *)(data_ov005_02138dc0 + 0x3e8) * 5;
        s32 id = ((s8 *)(q + 0x74))[i];
        if (id == 0) goto done;
        r = func_020a506c(tmp, *(u16 *)(p8 + id * 2 + 0x2c));
        w1: if (func_020a5178() == 0) { obj->cb(1); goto w1; }
        *(data_ov005_02138dc0 + n + 0x154) = r + 0xd;
        r = 0;
        func_02085c0c(buf + n * 128, tmp, 0, 3, 0x10, 0x10, r);
        n++;
        i++;
    }
cond:
    if (i < 5) goto body;
done:
    r = func_020a506c(data_ov005_02138dc0 + 0x400, *(u16 *)(p8 + *(s32 *)(data_ov005_02138dc0 + 0x3e8) * 2 + 0x5c));
    func_020a512c(5);
    w2: if (func_020a5178() == 0) { obj->cb(1); goto w2; }
    *(u32 *)(data_ov005_02138dc0 + 0x3fc) = func_020a5278(data_0211e1ec, 1, 3);
    *(s32 *)(data_ov005_02138dc0 + 0x480) = r;
    w3: if (func_020a3ef4() == 0) { obj->cb(1); goto w3; }
    func_020a5000(3);
    func_02011e04(*(u8 **)(data_ov005_02138dc0 + 0xa8) + 0x6000, buf, 0x200);
    func_0201f188(buf);
}
