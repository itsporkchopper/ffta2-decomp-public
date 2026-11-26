#include "types.h"
#pragma opt_common_subs off
typedef struct {
    u32 f0, f4, f8, fc;
    s16 f10, f12;
    u8 f14, f15;
    u16 pad16;
    u32 f18, f1c;
    u32 g0 : 1;
    u32 g1 : 1;
    u32 g2 : 1;
    u32 g3 : 1;
    u32 pad : 28;
    s16 f24, f26;
    u32 f28, f2c;
    u32 d : 2;
    u32 e : 1;
    u32 pad2 : 29;
} S;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 func_020e6010(void *p);
extern void func_020e5354(void);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern u8 func_ov007_021359e8(u32 a, u32 b);

u32 MenuWidget_CreateIndexedMessageRequest(u8 *a, u32 sel, u16 b)
{
    S s;
    u32 r;
    MI_CpuFill8(&s, 0, 0x34);
    s.f28 = (u32)a;
    s.f24 = b;
    MI_CpuFill8(&s, 0, 0x24);
    s.f1c = 1;
    s.f1c = 1;
    s.g1 = 1;
    s.fc = 0;
    s.f8 = 1;
    s.f18 = 0;
    s.f0 = 0;
    s.fc = 0;
    s.f18 = 0;
    s.f1c = 1;
    s.f10 = 0x7fff;
    s.f4 = 2;
    s.f8 = 1;
    s.f0 = 0;
    s.f12 = -24;
    s.g3 = 1;
    switch (sel) {
    case 0:
        s.f14 = func_ov007_021359e8(0xa7f8, 0x41);
        if (s.f14 < 0xf8) {
            s.f14 = 0xf8;
        }
        s.f15 = 0x38;
        break;
    case 1:
        s.f14 = func_ov007_021359e8(0xa410, 0x48);
        if (s.f14 < 0xf8) {
            s.f14 = 0xf8;
        }
        s.f15 = 0x38;
        break;
    }
    r = func_020e6010(&s);
    func_020e5354();
    UiTextPanel_SetGroupOffset(0, 0, 0);
    UiTextPanel_SetGroupOffset(2, 0, 0xad);
    UiTextPanel_Show(0, 0x20, 0x23de, 0);
    return r;
}
