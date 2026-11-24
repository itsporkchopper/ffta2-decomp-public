#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off

typedef struct { u32 f0; u32 f4; u32 f8; s16 fc; s16 fe; s16 f10; s16 f12; } G;
typedef struct { u8 pad[0x34]; u32 f34; } G6;
extern G data_02132bc4[];
extern G6 data_02132634[];
extern u32 data_021326d4;

extern void Bg_SetSubScroll(u32 a, s32 b, u32 c);
extern u32 Pad_GetPressed(void);
extern void func_02111568(void);
extern void func_02111504(void);
extern void func_0210e3e0(void);
extern void func_0210e378(void);
extern void func_021121f0(u32 a);

void func_0210ecf4(void)
{
    s16 m;
    u32 one;
    switch (data_02132bc4[0].f8) {
    case 0:
        Bg_SetSubScroll(3, 0x7e - data_02132bc4[0].fc, 1);
        return;
    case 1:
        data_02132bc4[0].fc = data_02132bc4[0].fc + data_02132bc4[0].f12;
        data_02132634[0].f34 = 1;
        m = data_02132bc4[0].f10;
        if (data_02132bc4[0].fc <= m) {
            data_02132bc4[0].fc = m;
            data_02132bc4[0].f12 = 0;
            data_02132bc4[0].f8 = 2;
        }
        Bg_SetSubScroll(3, 0x7e - data_02132bc4[0].fc, 1);
        return;
    case 2:
        if (data_02132bc4[0].f0 != 4) return;
        if (Pad_GetPressed() & 0x20) {
            func_02111568();
            return;
        }
        if ((Pad_GetPressed() & 0x10) == 0) return;
        func_02111504();
        return;
    case 3:
        data_02132bc4[0].fc = data_02132bc4[0].fc + data_02132bc4[0].f12;
        data_02132634[0].f34 = 1;
        m = data_02132bc4[0].f10;
        if (data_02132bc4[0].fc >= m) {
            data_02132bc4[0].fc = m;
            func_0210e3e0();
            func_0210e378();
        } else {
            if (data_021326d4 == 2) data_021326d4 = 0;
        }
        Bg_SetSubScroll(3, 0x7e - data_02132bc4[0].fc, 1);
        return;
    case 4:
        one = 1;
        data_02132bc4[0].fc = data_02132bc4[0].fc + data_02132bc4[0].f12;
        data_02132634[0].f34 = one;
        m = data_02132bc4[0].f10;
        if (data_02132bc4[0].fc >= m + data_02132bc4[0].f12) {
            data_02132bc4[0].fc = m;
            func_0210e3e0();
            data_02132bc4[0].f0 = 0;
            data_02132bc4[0].f8 = 0;
            func_021121f0(data_02132bc4[0].f4);
        } else {
            if (data_021326d4 == 2 && data_02132bc4[0].f4 != 2) data_021326d4 = 0;
        }
        Bg_SetSubScroll(3, 0x7e - data_02132bc4[0].fc, 1);
        return;
    }
}
