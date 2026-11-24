#include "types.h"

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad1[4];
    s32 f28;
    s32 f2c;
    u8 pad2[8];
    s32 f38;
    s32 f3c;
} G;

typedef struct {
    u8 pad[0x18];
    s32 f18;
    s32 f1c;
} A;

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    s32 f20;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
} E;

extern G gItemInfoState;
extern A data_02132778;
extern A data_02132754;
extern E data_02132704[2];
extern void func_020a1b3c(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern void ItemInfo_BeginSharedGraphicsLoad(void);
extern s32 MenuGraphics_FinishResourceLoad(void *);
extern s32 func_02101f58(void *);
extern s32 MenuGraphics_FinishTilemapLoad(void *);
extern s32 ItemInfo_PollSharedGraphicsLoad(void);
extern void func_02101da8(void *);
extern void func_0210206c(void *, s32);
extern void func_021023e4(void *, s32);
extern s32 func_02101e54(void *);
extern s32 func_0210219c(void *);
extern s32 func_02102514(void *);
extern void func_02112384(void);

void func_021125e4(u8 *o)
{
    s32 s;
    gItemInfoState.f20 = 1;
    gItemInfoState.f3c = 0;
    gItemInfoState.f2c = 0;
    func_020a1b3c(4);
    MI_CpuFill8(&data_02132778, 0, 0x24);
    data_02132778.f18 = -1;
    data_02132778.f1c = 5;
    MI_CpuFill8(&data_02132754, 0, 0x24);
    data_02132754.f1c = -1;
    MI_CpuFill8(&data_02132704[0], 0, 0x28);
    data_02132704[0].f1c = -1;
    data_02132704[0].f20 = 5;
    data_02132704[0].b2 = 1;
    data_02132704[0].b0 = 1;
    MI_CpuFill8(&data_02132704[1], 0, 0x28);
    data_02132704[1].f1c = -1;
    data_02132704[1].f20 = 5;
    data_02132704[1].b2 = 1;
    data_02132704[1].b0 = 1;
    MenuGraphics_BeginResourceLoad(&data_02132778, 0x41, 2);
    MenuGraphics_BeginResourceLoad(&data_02132754, 0x42, 2);
    MenuGraphics_BeginResourceLoad(&data_02132704[0], 0x43, 2);
    MenuGraphics_BeginResourceLoad(&data_02132704[1], 0x44, 2);
    ItemInfo_BeginSharedGraphicsLoad();
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(&data_02132778) != 0
            && func_02101f58(&data_02132754) != 0
            && MenuGraphics_FinishTilemapLoad(&data_02132704[0]) != 0
            && MenuGraphics_FinishTilemapLoad(&data_02132704[1]) != 0) break;
        (*(void (**)(s32))(o + 0xc))(1);
    }
    s = 1;
    goto c1;
b1:
    (*(void (**)(s32))(o + 0xc))(s);
c1:
    if (ItemInfo_PollSharedGraphicsLoad() == 0) goto b1;
    func_02101da8(&data_02132778);
    func_0210206c(&data_02132754, 0);
    func_021023e4(&data_02132704[0], 0);
    func_021023e4(&data_02132704[1], 2);
    for (;;) {
        if (func_02101e54(&data_02132778) != 0
            && func_0210219c(&data_02132754) != 0
            && func_02102514(&data_02132704[0]) != 0
            && func_02102514(&data_02132704[1]) != 0) break;
        (*(void (**)(s32))(o + 0xc))(1);
    }
    func_02112384();
    gItemInfoState.f3c = 1;
    goto c2;
b2:
    if (gItemInfoState.f38 != 0) {
        gItemInfoState.f38 = 0;
        func_02112384();
    }
    (*(void (**)(s32))(o + 0xc))(1);
c2:
    if (gItemInfoState.f2c == 0) goto b2;
    gItemInfoState.f20 = 0;
    gItemInfoState.f28 = 0;
}
