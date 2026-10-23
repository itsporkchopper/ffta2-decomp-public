#include "types.h"
extern struct { s16 f0; s16 f2; u32 pad[4]; s32 f14; u32 pad2; u32 f1c; u32 f20; } data_02130174;
extern struct { u32 pad; u32 f4; } data_0211d2ac;
extern struct { u32 pad[3]; u8 *fc; } data_02130d78;
extern void func_020883f4(s32, s32, s32);
extern void func_020af564(s32, u32);
extern void func_020aa120(void);
extern void func_020aa268(void);
extern void func_02102a44(s32, s32);
extern void func_02000c90(s32 *, u32, u32);
extern u8 *func_02102a10(void);
extern void func_020a652c(u8 *, u32, u32, s32, u32, s32);
extern void func_02007b7c(u8 *, u32);
extern void func_020054d8(u8 *, u32, u32);
#pragma opt_propagation off
#pragma opt_lifetimes off
void func_020af900(u32 a)
{
    s32 v[4];
    s32 r4;
    s32 r5;
    s32 r6;
    s32 r7;
    vu16 *vc;
    if (data_02130174.f14 != 6) {
        data_0211d2ac.f4 = 0;
    } else {
        data_0211d2ac.f4 = 1;
    }
    r5 = 4;
    data_02130174.f14 = r5;
    func_020883f4(2, 0x100, 0xc0);
    data_02130174.f0 = 0x100;
    data_02130174.f2 = 0;
    func_020af564(2, a);
    data_02130174.f20 = 1;
    if (data_0211d2ac.f4 == 0) {
        return;
    }
    vc = (vu16 *)0x4000006;
w:
    if ((s32)*vc < 0x60) goto w;
    if ((s32)*vc > 0x96) goto w;
    func_020aa120();
    func_020aa268();
    func_02102a44(0, -1);
    func_02000c90(v, 0x1000, 0x1000);
    r7 = v[0] >> 4;
    r6 = v[1] >> 4;
    r5 = v[2] >> 4;
    r4 = v[3] >> 4;
    *(s16 *)(func_02102a10() + 0x86) = r7;
    *(s16 *)(func_02102a10() + 0x8e) = r6;
    *(s16 *)(func_02102a10() + 0x96) = r5;
    *(s16 *)(func_02102a10() + 0x9e) = r4;
    func_020a652c(data_02130d78.fc + 0x28, 0xec, 0x40, -1, 1, -1);
    func_02007b7c(func_02102a10(), 0x400);
    func_020054d8(func_02102a10(), 0, 0x400);
}
