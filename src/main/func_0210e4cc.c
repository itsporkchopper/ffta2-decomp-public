#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u32 w[10]; } W;
typedef struct { u8 pad[0xc]; void (*fn)(u32 a); } O;
typedef struct { u8 pad[0xc]; u32 fc; u8 pad2[0x2c]; u32 f3c; } G6;

extern W data_02132ba0;
extern W data_02132b7c;
extern W data_02132b2c;
extern W data_02132b54;
extern W data_02132ae0;
extern W data_02132abc;
extern W data_02132b08;
extern u8 data_0213279c[];
extern u8 data_021327b8[];
extern u8 data_021327bc[];
extern u8 data_021327b4[];
extern u32 data_02132674[];
extern u8 data_02132d50[];
extern u8 data_02132c14[];
extern G6 gItemInfoState;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, u32 a, u32 b);
extern BOOL MenuGraphics_FinishResourceLoad(void *p);
extern BOOL func_02101f58(void *p);
extern BOOL MenuGraphics_FinishTilemapLoad(void *p);
extern BOOL func_021026a4(void *p);
extern void func_02101df8(void *p);
extern void func_02101d4c(void *p);
extern void func_021020b0(void *p, u32 a);
extern void func_0210241c(void *p, u32 a);
extern void func_0210289c(void *p);
extern void func_021025a8(void *p, u32 a, u32 b);
extern u32 G2S_GetBG2ScrPtr(void);
extern u32 ResourceHeap_Alloc(u32 a, u32 b);
extern void func_0210dd8c(void);
extern void func_02102e30(void *o, u32 a, void *b);

void func_0210e4cc(u32 sel, O *o)
{
    s32 i;
    s32 m;
    u32 base;
    u32 off;
    u8 *e;

    MI_CpuFill8(&data_02132ba0, 0, 0x24);
    data_02132ba0.w[6] = -1;
    data_02132ba0.w[7] = 5;
    MenuGraphics_BeginResourceLoad(&data_02132ba0, 0x25, 2);

    MI_CpuFill8(&data_02132b7c, 0, 0x24);
    data_02132b7c.w[7] = -1;
    data_02132b7c.w[8] |= 2;
    MenuGraphics_BeginResourceLoad(&data_02132b7c, 0x26, 0);

    MI_CpuFill8(&data_02132b2c, 0, 0x28);
    data_02132b2c.w[7] = -1;
    data_02132b2c.w[8] = 5;

    MI_CpuFill8(&data_02132b54, 0, 0x28);
    *(u32 *)((u8 *)&data_02132b2c + 0x44) = -1;
    *(u32 *)((u8 *)&data_02132b2c + 0x48) = 5;
    switch (sel) {
    case 0:
        MenuGraphics_BeginResourceLoad(&data_02132b2c, 0x27, 2);
        MenuGraphics_BeginResourceLoad(&data_02132b54, 0x28, 2);
        break;
    case 1:
        MenuGraphics_BeginResourceLoad(&data_02132b2c, 0x27, 2);
        MenuGraphics_BeginResourceLoad(&data_02132b54, 0x29, 2);
        break;
    }
    for (;;) {
        o->fn(1);
        if (MenuGraphics_FinishResourceLoad(&data_02132ba0) == 0) continue;
        if (func_02101f58(&data_02132b7c) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&data_02132b2c) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&data_02132b54) == 0) continue;
        break;
    }
    func_02101df8(&data_02132ba0);
    func_021020b0(&data_02132b7c, 0);
    func_0210241c(&data_02132b2c, 0);
    func_0210241c(&data_02132b54, 2);

    MI_CpuFill8(&data_02132ae0, 0, 0x28);
    data_02132ae0.w[7] = -1;
    data_02132ae0.w[8] = 5;
    MenuGraphics_BeginResourceLoad(&data_02132ae0, 0x2b, 2);

    MI_CpuFill8(&data_02132abc, 0, 0x24);
    data_02132abc.w[7] = -1;
    data_02132abc.w[8] |= 2;
    MenuGraphics_BeginResourceLoad(&data_02132abc, 0x40, 0);

    MI_CpuFill8(&data_02132b08, 0, 0x24);
    data_02132b08.w[6] = -1;
    data_02132b08.w[7] = 5;
    MenuGraphics_BeginResourceLoad(&data_02132b08, 0x2a, 2);

    for (;;) {
        o->fn(1);
        if (func_021026a4(&data_02132ae0) == 0) continue;
        if (MenuGraphics_FinishResourceLoad(&data_02132b08) == 0) continue;
        if (func_02101f58(&data_02132abc) == 0) continue;
        break;
    }
    MI_CpuCopy8((u8 *)data_02132ae0.w[6] + 0x2d00, data_02132d50, 0x100);
    func_02101d4c(&data_02132b08);
    func_0210289c(&data_02132ae0);
    gItemInfoState.fc = data_02132abc.w[6];
    data_02132abc.w[6] = 0;

    if (sel == 0) {
        i = 0;
        goto c1;
b1:
        off = i * 0x28;
        e = data_0213279c + off;
        MI_CpuFill8(e, 0, 0x28);
        *(volatile u32 *)(data_021327b8 + off) = -1;
        *(volatile u32 *)(data_021327bc + off) = 5;
        *(volatile u32 *)(data_0213279c + off + 0x24) |= 2;
        MenuGraphics_BeginResourceLoad(e, i + 0x2c, 0);
        i++;
c1:
        if (i < 0x14) goto b1;
        do {
            o->fn(1);
            i = 0;
            goto c2;
b2:
            if (MenuGraphics_FinishTilemapLoad(data_0213279c + i * 0x28) == 0) goto d2;
            i++;
c2:
            if (i < 0x14) goto b2;
d2:
            ;
        } while (i != 0x14);
        i = 0;
        goto c3;
b3:
        if (i == 0) base = G2S_GetBG2ScrPtr();
        else base = *(u32 *)(data_021327b4 + (i - 1) * 0x28);
        data_02132674[i] = ResourceHeap_Alloc(4, 0x68);
        m = 0;
        goto c4;
b4:
        MI_CpuCopy8((u8 *)base + ((m + 9) * 0x20 + 0xc) * 2, (u8 *)data_02132674[i] + m * 8, 8);
        m++;
c4:
        if (m < 0xd) goto b4;
        if (i > 0) func_021025a8(data_0213279c + (i - 1) * 0x28, 2, 0);
        i++;
c3:
        if (i < 0x15) goto b3;
    }
    func_0210dd8c();
    func_02102e30(o, 1, data_02132c14);
    gItemInfoState.f3c = 1;
}
