#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
} A;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
} E;

extern A data_02128014;
extern u8 data_0211bedc[];
extern struct {
    u8 pad[0x284];
    u32 *p284;
} data_02128068;
extern u8 data_02128308[];
extern E data_02128584[];
extern u8 data_02128340[];
extern void func_020d6cac(u32);
extern void func_0202532c(u32);
extern void func_0202833c(void);
extern void func_02030454(u32);
extern void func_02009594(void *, u32, u32);

void func_02024f18(void)
{
    E *e;
    s32 i;

    if (data_02128014.w10 != 0) {
        return;
    }
    data_02128014.w10 = 1;
    if (data_02128014.w8 != 0) {
        func_020d6cac(1);
        data_0211bedc[0x7d] = 0;
        func_0202532c(data_02128014.w8);
        data_02128014.w8 = 0;
        data_02128014.wc = 0;
    }
    if (data_02128068.p284 != 0) {
        func_0202532c(*data_02128068.p284);
    }
    func_0202833c();
    func_02009594(data_02128308, 0, 0x38);
    i = 0;
    goto cond;
body:
    e = &data_02128584[i];
    if (e->w4 != 0) {
        func_02030454(e->w4);
        e->w4 = 0;
    }
    if (e->w8 != 0) {
        func_02030454(e->w8);
        e->w8 = 0;
    }
    if (e->wc != 0) {
        func_02030454(e->wc);
        e->wc = 0;
    }
    func_02009594(e, 0, 0x14);
    i++;
cond:
    if (i < 0x12) goto body;
    func_02009594(data_02128340, 0, 0x424);
}
