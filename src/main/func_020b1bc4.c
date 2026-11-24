#include "types.h"

typedef struct {
    u32 f0;
    u8 pad4[0x24 - 4];
    u8 f24[0x24];
    u8 f48;
    u8 pad49[7];
    u8 f50;
    u8 pad51[0x62 - 0x51];
    u8 f62;
    u8 pad63;
    u32 f64;
    u16 f68;
    u8 f6a;
    u8 f6b;
    u32 f6c;
    u32 f70;
    u32 f74;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 4;
    u32 b7 : 1;
    u32 b8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

typedef struct {
    u32 a, b, c;
} V3;

extern const V3 data_0211a998;
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void func_020b18dc(void *p, u8 v);
extern void UiObj_SetRect(O *o, s32 a, s32 b, s32 c, s32 d);
extern void Stub_ReturnZero();
extern void UiObj_CallHandler(O *o, void *p);

void func_020b1bc4(O *o, u32 size, u32 vt, V3 *src, u32 flag, u32 flag2)
{
    V3 v = data_0211a998;

    MI_CpuFill8(o, 0, size);
    if (vt == 0) {
        vt = (u32)Stub_ReturnZero;
    }
    o->f0 = vt;
    o->f6b = 0;
    o->b2 = 1;
    o->b1 = flag;
    o->b7 = 0;
    o->f6a = 0x80;
    o->f74 = 0;
    o->f68 = 100;
    o->f64 = 0x1000;
    if (flag2 != 0) {
        o->busy = 1;
        o->id = 0xff;
    }
    o->f62 = 0;
    o->f48 = 0;
    o->f50 = 0;
    if (o != 0) {
        func_020b18dc(o->f24, 0x18);
    }
    if (o != 0) {
        o->f70 = 0x4650;
    }
    UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
    if (src != 0) {
        v.b = src->b;
        v.c = src->c;
    }
    UiObj_CallHandler(o, &v);
}
