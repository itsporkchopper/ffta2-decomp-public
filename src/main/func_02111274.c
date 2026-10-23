#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 padc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 pad28; u32 f2c; u32 f30; u32 f34; u32 f38; } data_02132634;
extern struct { u32 f0; u32 pad; u32 f8; } data_02132bc4;
extern u8 data_021326d4[];
extern u32 data_0211e87c;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } S;

extern void func_0210e494();
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_0210e4cc(s32 a, S *s);
extern void func_021121f0(u32 a);
extern void func_0210ecf4(void);
extern void func_0210f920(void);
extern void func_0210eed0(u32 a);
extern void func_02110504(void);
extern void func_0210fa20(s32 a);

void func_02111274(S *s)
{
    data_02132634.f8 = 1;
    func_0210e494();
    func_02009594(data_021326d4, 0, 0x14);
    data_02132634.f20 = 1;
    func_0210e4cc(0, s);
    if (data_02132634.f14 != 0) {
        func_021121f0(data_0211e87c);
    }
    goto cond;
body:
    func_0210ecf4();
    if (data_02132634.f38 != 0) {
        data_02132634.f38 = 0;
        data_02132634.f0 = 0;
        data_02132634.f1 = 0;
        func_0210f920();
        func_0210eed0(data_02132bc4.f0);
        func_02110504();
    } else if (data_02132634.f34 != 0) {
        data_02132634.f34 = 0;
        func_0210fa20(1);
    } else if (data_02132634.f30 != 0) {
        data_02132634.f30 = 0;
        func_0210eed0(data_02132bc4.f0);
        func_0210fa20(1);
    }
    s->cb(1);
cond:
    if (data_02132634.f2c == 0) goto body;
    data_02132634.f20 = 0;
}
