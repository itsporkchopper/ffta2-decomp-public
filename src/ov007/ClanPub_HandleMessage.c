#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u8 b7c, b7d, b7e, b7f;
    u16 h80;
    u8 b82, b83;
    u8 pad1[0x88 - 0x84];
    u8 b88, b89;
    u8 pad2[0x9c - 0x8a];
    s32 f9c_0 : 1;
    s32 f9c_1 : 1;
    s32 f9c_rest : 30;
    u32 pad3;
    s32 fa4;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 b7 : 1;
    s32 brest : 24;
    u8 pad4[0x2bc - 0xac];
    u32 f2bc, f2c0, f2c4, f2c8, f2cc, f2d0, f2d4, f2d8, f2dc;
} S;

typedef struct {
    u32 kind;
    u32 f4;
    u32 f8;
} M;

typedef struct {
    u8 b0;
    u8 pad[3];
    u32 f4;
    u8 f8[0x20];
    u8 f28[0x1f0];
} R;

extern u8 data_ov007_02142284[];
extern S *gClanPubWindow;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 ResourceLoad_Start(void *a, u32 b, void *c);
extern void ResourceLoad_RequestDestroy(u32 a);
extern void UiObj_SetRect(S *a, u32 b, u32 c, u32 d, u32 e);
extern u32 Stub_ReturnZero(S *a, u32 b);
extern void UiObj_ShowTree(S *a);
extern void func_020f5b00(u32 a, void *b);
extern void MenuWidget_SetResourceSource(u32 a);
extern void MenuWidget_SetVariantSelector(u32 a);
extern void func_02089360(void);
extern void func_020893c0(void);
extern u32 Task_Create(u32 a, void *b, u32 c, u32 d);
extern void Task_Kill(u32 a);
extern void func_ov007_02132ff4(void);
extern void func_ov007_02133000(void);
extern void ClanPub_UpdateEntries(S *a);
extern void ClanPub_SetState(S *a, u32 b);
extern u32 ClanPub_ProcessState(S *a);
extern s32 func_020acea4(u32 a);
extern void func_020cba08(void);

u32 ClanPub_HandleMessage(S *a, M *m)
{
    switch (m->kind) {
    case 1: {
        R *r = (R *)m->f8;
        *(u32 *)((u8 *)a + 0xa8) = 0;
        a->h80 = m->f4;
        a->b7d = 0;
        a->b7e = 0;
        a->b82 = 0;
        a->b83 = 0;
        a->f2bc = 0;
        a->f2c0 = 0;
        a->f2c4 = 0;
        a->f2c8 = 0;
        a->f2d0 = 0;
        a->f2cc = 0;
        MI_CpuFill8((u8 *)a + 0xac, 0, 0x20);
        MI_CpuFill8((u8 *)a + 0xcc, 0, 0x1f0);
        if (r != 0) {
            a->b83 = r->b0;
            MI_CpuCopy8(r->f8, (u8 *)a + 0xac, 0x20);
            MI_CpuCopy8(r->f28, (u8 *)a + 0xcc, 0x1f0);
            a->b4 = r->f4;
            if (a->b4) {
                a->b7 = 1;
            }
        }
        a->f2d4 = ResourceLoad_Start(data_ov007_02142284, 0xc, a);
        a->b7c = 1;
        UiObj_SetRect(a, 0, 0, 0x100, 0xc0);
        MenuWidget_SetResourceSource(2);
        MenuWidget_SetVariantSelector(0);
        func_02089360();
        a->f2d8 = Task_Create(3, func_ov007_02132ff4, 0, 0xa4);
        a->f2dc = Task_Create(3, func_ov007_02133000, 0, 0xa4);
        gClanPubWindow = a;
        break;
    }
    case 7:
        func_020f5b00(a->h80, &a->b88);
        if (a->f9c_1) {
            a->b89 = 1;
        }
        UiObj_ShowTree(a);
        break;
    case 5:
        ClanPub_UpdateEntries(a);
        ClanPub_SetState(a, 2);
        break;
    case 8: {
        u32 r;
        if (a->b3) {
            if (func_020acea4(a->f2bc) != 0) {
                a->b3 = 0;
            }
        }
        r = ClanPub_ProcessState(a);
        if (r != 0) {
            ClanPub_SetState(a, r);
        }
        break;
    }
    case 16:
        a->fa4 = (s16)m->f4;
        break;
    case 17:
        a->fa4 = -1;
        break;
    case 6:
        a->b2 = 1;
        break;
    case 2:
        if (a->b0) {
            func_020cba08();
            a->b0 = 0;
        }
        ResourceLoad_RequestDestroy(a->f2d4);
        func_020893c0();
        if (a->f2d8 != 0) {
            Task_Kill(a->f2d8);
            a->f2d8 = 0;
        }
        if (a->f2dc != 0) {
            Task_Kill(a->f2dc);
            a->f2dc = 0;
        }
        gClanPubWindow = 0;
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
