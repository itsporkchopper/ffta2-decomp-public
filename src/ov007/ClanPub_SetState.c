#include "types.h"

typedef struct S {
    u8 pad0[0x7c];
    u8 f7c;
    u8 f7d;
    u8 f7e;
    u8 f7f;
    u16 id;
    u8 count;
    u8 idx;
    u8 f84;
    u8 pad85[0x8c - 0x85];
    u16 ids[10];
    u8 pada0[0xa8 - 0xa0];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 b7 : 1;
    s32 padaa : 24;
    u8 fac[0x8];
    u8 fb4[0x2c0 - 0xb4];
    u32 f2c0;
    u32 f2c4;
    u32 f2c8;
    u32 f2cc;
    u32 f2d0;
} S;

typedef struct Q {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    s16 h10;
    s16 h12;
    u32 w14;
    u32 w18;
    u32 w1c;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 pad20 : 28;
    u16 h24;
    u16 pad26;
    S *p28;
    u16 h2c;
    u16 pad2e;
    s32 f0 : 1;
    s32 pad30 : 31;
} Q;

typedef struct F { s32 b0 : 1; s32 b1 : 1; s32 pad : 30; } F;

extern u8 data_ov007_021421c8[];
extern u32 data_02131b88;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 a);
extern u32 MenuWidget_CreateCompositeMenu(u32 a, u32 b, void *c, u32 d);
extern u32 ClanPub_GetAdjustedRosterCount(S *a, s32 i);
extern void MenuWidget_Destroy(u32 a);
extern void ClanPub_SetEntrySlots(S *a, s32 idx, void *src, s32 cnt, s32 flag);
extern u32 func_ov007_0213451c(S *a);
extern void func_ov007_021340a4(S *a);
extern u32 ClanPub_CreatePresetContentLists(u32 a, u32 b);
extern void Sound_PlayMenuEffect(u32 a);
extern u32 func_020f5054(u32 a);
extern BOOL func_ov007_02133fdc(S *a);
extern BOOL func_020f5230(u32 a);
extern u32 func_020e6010(Q *q);
extern void func_020e5354(void);
extern void MenuWidget_CloseTree(u32 a);
extern void func_ov007_0213413c(S *a, u32 b);
extern void func_ov007_021344ac(S *a);
extern u32 ClanPub_GetResource(void);
extern u8 *ClanPub_GetSelectedEntry(S *a);
extern u32 ClanPub_CreateEntryHeader(u32 a, u32 b, u32 c, u32 d);
extern void ClanPub_SuspendMapCursor(void);
extern void MenuWidget_SetInteractionEnabled(u32 a, u32 b);
extern void func_0208a49c(u32 a, u32 b, u32 c, u32 d);

u32 ClanPub_SetState(S *a, u32 state)
{
    Q q;
    F fl;
    u8 arr[6];
    u32 r4;
    u32 k;
    u8 *e;
    if (a == 0) {
        return 0;
    }
    switch (state) {
    case 2:
        arr[0] = data_ov007_021421c8[0xb4];
        arr[1] = data_ov007_021421c8[0xb5];
        arr[2] = data_ov007_021421c8[0xb6];
        arr[3] = data_ov007_021421c8[0xb7];
        arr[4] = data_ov007_021421c8[0xb8];
        arr[5] = data_ov007_021421c8[0xb9];
        MI_CpuFill8(&fl, 0, 4);
        fl.b1 = 1;
        r4 = MenuWidget_GetEntryDisplayVariant(a->id);
        a->f2c4 = MenuWidget_CreateCompositeMenu(arr[r4], a->id, &fl, 0);
        a->f84 = ClanPub_GetAdjustedRosterCount(a, -1);
        if (a->f84 == 0) {
            a->b5 = 1;
        }
        break;
    case 4:
        if (a->f2c8 != 0) {
            MenuWidget_Destroy(a->f2c8);
        }
        ClanPub_SetEntrySlots(a, a->idx, a->fb4, 6, 1);
        r4 = func_ov007_0213451c(a);
        if (r4 == 0xff) {
            a->idx = a->count;
        } else {
            a->idx = r4;
        }
        func_ov007_021340a4(a);
        a->f2c8 = ClanPub_CreatePresetContentLists(a->id, r4);
        a->b4 = 0;
        Sound_PlayMenuEffect(0xc);
        break;
    case 6:
        r4 = 0;
        MI_CpuFill8(&q, 0, 0x34);
        MI_CpuFill8(&q, 0, 0x24);
        q.w1c = 1;
        q.b3 = 1;
        q.wc = 0;
        q.w18 = 0;
        q.w1c = 1;
        q.h10 = 0x7fff;
        q.h12 = 0x7fff;
        q.w4 = 0;
        q.w8 = 1;
        q.w0 = 1;
        q.p28 = a;
        q.b0 = 1;
        switch (a->f7e) {
        case 1:
            if (a->b6 != 0) {
                q.h24 = 0xafff;
                data_02131b88 = func_020f5054(a->id);
            } else if (func_ov007_02133fdc(a) == 0) {
                q.h24 = 0xb002;
            } else {
                q.f0 = 1;
                q.h24 = 0xb006;
            }
            break;
        case 2:
            q.f0 = 1;
            q.h24 = 0xb000;
            break;
        case 7:
            if (func_020f5230(a->ids[a->idx]) != 0) {
                q.h24 = 0xb060;
            } else {
                q.h24 = 0xb003;
            }
            r4 = 1;
            break;
        }
        if (q.f0 == 0) {
            q.h2c = 3;
        }
        a->f2d0 = func_020e6010(&q);
        func_020e5354();
        if (r4 == 0) {
            Sound_PlayMenuEffect(1);
        }
        break;
    case 8:
        MenuWidget_CloseTree(a->f2c8);
        func_ov007_0213413c(a, 0);
        break;
    case 10:
        func_ov007_021344ac(a);
        k = ClanPub_GetResource();
        e = ClanPub_GetSelectedEntry(a);
        if (a->b7 == 0) {
            MI_CpuCopy8(e, a->fac, 0x20);
        }
        a->f2c0 = ClanPub_CreateEntryHeader(e[2], a->idx, a->count, k);
        a->b4 = 1;
        Sound_PlayMenuEffect(0xc);
        break;
    case 11:
        ClanPub_SuspendMapCursor();
        if (a->f2c0 != 0) {
            MenuWidget_CloseTree(a->f2c0);
            Sound_PlayMenuEffect(5);
        }
        break;
    case 12:
        switch (a->f7d) {
        case 1:
            MenuWidget_SetInteractionEnabled(a->f2c8, 0);
            a->f7f = 8;
            break;
        case 2:
            a->f7f = 8;
            break;
        case 3:
            MenuWidget_SetInteractionEnabled(a->f2c8, 0);
            a->f7f = 8;
            break;
        }
        break;
    case 15:
        if (a->f2c0 != 0) {
            MenuWidget_CloseTree(a->f2c0);
        }
        if (a->f2c8 != 0) {
            MenuWidget_CloseTree(a->f2c8);
        }
        func_ov007_0213413c(a, 0);
        if (a->f2c4 != 0) {
            MenuWidget_CloseTree(a->f2c4);
            Sound_PlayMenuEffect(5);
        }
        func_0208a49c(1, 3, 0x10, 0);
        break;
    }
    a->f7c = state;
    return 1;
}
