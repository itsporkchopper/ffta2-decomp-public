#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 padc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 pad28; u32 f2c; u32 f30; u32 f34; u32 f38; } data_02132634;
extern void func_0210e940(void);
extern void func_0210e474(void);
extern void func_0210f9ec(void);
extern void func_020a1b3c(s32 a);
extern void ResourceHeap_Free(s32 a, u32 b);
extern void func_0210ddd4(void);

void func_021113b4(void)
{
    u32 v;
    data_02132634.f2c = 1;
    data_02132634.f14 = 0;
    func_0210e940();
    func_0210e474();
    func_0210f9ec();
    func_020a1b3c(0);
    v = data_02132634.f24;
    if (v != 0) {
        ResourceHeap_Free(4, v);
        data_02132634.f24 = 0;
    }
    v = data_02132634.f10;
    if (v != 0) {
        ResourceHeap_Free(4, v);
        data_02132634.f10 = 0;
    }
    v = data_02132634.f18;
    if (v != 0) {
        ResourceHeap_Free(4, v);
        data_02132634.f18 = 0;
    }
    func_0210ddd4();
}
