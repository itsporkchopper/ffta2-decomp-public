#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct { u16 a; u16 b; u8 c; u8 d; u8 e[2]; } E8;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u8 pad6[0xa];
    u32 *f10;
    u32 f14;
    u32 *f18;
    s32 f1c;
    u32 f20;
    E8 *f24;
} G;
typedef struct { u8 pad[5]; u8 lo : 4; u8 f : 1; } B5;
typedef struct {
    s32 b0 : 8;
    u32 b1 : 8;
    u32 : 8;
    u32 p24 : 1;
    u32 p25 : 1;
    u32 z : 1;
    u32 w : 1;
    u32 u : 1;
} F;
typedef struct { u32 handle; u16 a; u8 pad[6]; } E12;
typedef struct { F f; E12 rows[3]; } L;

extern G gItemInfoState;
extern u16 gItemInfoDetailCachedMessageIds[];
extern s16 data_02132c14[];
extern s16 data_02132c82[];
extern u32 gItemInfoDetailTextHandles[];
extern u32 gItemInfoDetailTextHandleSlot1, gItemInfoDetailTextHandleSlot2, gItemInfoDetailTextHandleSlot3, gItemInfoDetailTextHandleSlot4;
extern u32 gItemInfoDetailTextHandleSlot5, gItemInfoDetailTextHandleSlot6, gItemInfoDetailTextHandleSlot7, gItemInfoDetailTextHandleSlot8, gItemInfoDetailTextHandleSlot9;

extern u32 Unit_GetProperty(u32 o, u32 i);
extern void MenuText_UpdateCachedMessage(void *p, u32 v, s32 a, s32 b, s32 c, void *q, s32 d);
extern void ItemInfo_UpdateItemIcon(u32 a, u32 b, u32 c);
extern void MenuText_ClearCachedMessage(void *p, void *q);
extern u32 func_020bc1e8(u32 o);
extern u32 ItemAbility_BuildLearningRows(u32 o, u32 h, u32 c, void *out);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ResourceHeap_Free(u32 a, void *p);
extern void *ResourceHeap_Alloc(u32 a, u32 n);
extern u32 Unit_BuildAbilityRows(u32 a, void *p, u32 o, void *f);
extern u32 Unit_GetAbilityProgressPointer(u32 o, u32 a, u32 b, u32 c, void *d, u32 e, u32 f);

void ItemInfo_RebuildDetailContent(u32 a)
{
    s32 i;
    E12 *e;
    u16 *r6 = gItemInfoDetailCachedMessageIds;
    s32 x, y;
    u32 t, v;
    L l;
    u16 vv;
    s32 n;
    E8 *e8;
    s32 idx;
    u32 o, a2, b;
    u16 *p;
    switch (a) {
    case 0:
        break;
    case 1: {
        if (gItemInfoState.f14 == 0) return;
        p = (u16 *)Unit_GetProperty(gItemInfoState.f14, 0x25);
        { u32 v_ = (u16)(p[0] + 0x2af8); MenuText_UpdateCachedMessage(gItemInfoDetailTextHandles, v_, data_02132c14[0x3e / 2], data_02132c14[0x40 / 2], 3, r6, 0); }
        ItemInfo_UpdateItemIcon(1, p[0], 3);
        { u32 v_ = (u16)(p[1] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot1, v_, data_02132c14[0x3e / 2], data_02132c14[0x42 / 2], 3, r6 + 1, 0); }
        ItemInfo_UpdateItemIcon(2, p[1], 3);
        { u32 v_ = (u16)(p[2] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot2, v_, data_02132c14[0x3e / 2], data_02132c14[0x44 / 2], 3, r6 + 2, 0); }
        ItemInfo_UpdateItemIcon(3, p[2], 3);
        { u32 v_ = (u16)(p[3] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot3, v_, data_02132c14[0x3e / 2], data_02132c14[0x46 / 2], 3, r6 + 3, 0); }
        ItemInfo_UpdateItemIcon(4, p[3], 3);
        { u32 v_ = (u16)(p[4] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot4, v_, data_02132c14[0x3e / 2], data_02132c14[0x48 / 2], 3, r6 + 4, 0); }
        ItemInfo_UpdateItemIcon(5, p[4], 3);
        { u32 v_ = (u16)((u16)Unit_GetProperty(gItemInfoState.f14, 0xa) + 0x7d0); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot5, v_, data_02132c14[0x3e / 2], data_02132c14[0x4a / 2], 3, r6 + 5, 0); }
        { u32 v_ = (u16)((u16)Unit_GetProperty(gItemInfoState.f14, 0xb) + 0x7d0); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot6, v_, data_02132c14[0x3e / 2], data_02132c14[0x4c / 2], 3, r6 + 6, 0); }
        if (func_020bc1e8(gItemInfoState.f14) != 0) {
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot7, 0x826, data_02132c14[0x3e / 2], data_02132c14[0x4e / 2], 3, r6 + 7, 0);
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot8, (u16)((u16)Unit_GetProperty(gItemInfoState.f14, 0x28) + 0xbb8), data_02132c14[0x3e / 2], data_02132c14[0x50 / 2], 3, r6 + 8, 0);
            { u32 v_ = (u16)((u16)Unit_GetProperty(gItemInfoState.f14, 0x29) + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot9, v_, data_02132c14[0x3e / 2], data_02132c14[0x52 / 2], 3, r6 + 9, 0); }
        } else {
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot7, (u16)((u16)Unit_GetProperty(gItemInfoState.f14, 0x28) + 0xbb8), data_02132c14[0x3e / 2], data_02132c14[0x4e / 2], 3, r6 + 7, 0);
            { u32 v_ = (u16)((u16)Unit_GetProperty(gItemInfoState.f14, 0x29) + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot8, v_, data_02132c14[0x3e / 2], data_02132c14[0x50 / 2], 3, r6 + 8, 0); }
            MenuText_ClearCachedMessage(&gItemInfoDetailTextHandleSlot9, r6 + 9);
        }
        return;
    }
    case 2:
    case 3: {
        { u32 v_ = (u16)(gItemInfoState.f4 + 0x2af8); MenuText_UpdateCachedMessage(gItemInfoDetailTextHandles, v_, data_02132c14[0x68 / 2], data_02132c14[0x6a / 2], 3, r6, 0); }
        ItemInfo_UpdateItemIcon(0, gItemInfoState.f4, 3);
        n = ItemAbility_BuildLearningRows(gItemInfoState.f14, gItemInfoState.f4, 3, &l.rows[0]);
        i = 0;
        goto c2;
    b2:
        if (i < n) {
            { u32 v_ = (u16)(l.rows[i].a + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[i + 1], v_, data_02132c14[0x6c / 2], data_02132c82[i], 3, r6 + (i + 1), 0); }
        } else {
            MenuText_ClearCachedMessage(&gItemInfoDetailTextHandles[i + 1], r6 + (i + 1));
        }
        i++;
    c2:
        if (i < 3) goto b2;
        return;
    }
    case 4: {
        MI_CpuFill8(&l.f, 0, 4);
        { G *g_ = &gItemInfoState;
        l.f.p24 = 0;
        l.f.p25 = 0;
        l.f.b1 = 5;
        switch (g_->f1c) {
        default:
            l.f.b0 = g_->f1c;
            l.f.z = 0;
            l.f.w = 0;
            vv = (u16)(l.f.b0 + 0x7d0);
            break;
        case 0x60:
            l.f.b0 = Unit_GetProperty(gItemInfoState.f14, 0xa);
            l.f.z = 0;
            l.f.w = 0;
            vv = (u16)(l.f.b0 + 0x7d0);
            break;
        case 0x61:
            l.f.b0 = Unit_GetProperty(gItemInfoState.f14, 0xb);
            l.f.z = 0;
            l.f.w = 0;
            vv = (u16)(l.f.b0 + 0x7d0);
            break;
        case 0x62:
            l.f.b0 = 0x56;
            l.f.z = 0;
            l.f.w = 0;
            vv = (u16)(l.f.b0 + 0x7d0);
            break;
        case 0x63:
            l.f.z = 1;
            l.f.u = 1;
            l.f.w = 0;
            vv = (u16)(Unit_GetProperty(gItemInfoState.f14, 0x28) + 0xbb8);
            break;
        case 0x64:
            l.f.u = 1;
            l.f.z = 0;
            l.f.w = 1;
            vv = (u16)(Unit_GetProperty(gItemInfoState.f14, 0x29) + 0xbb8);
            break;
        }
        }
        if (gItemInfoState.f24) ResourceHeap_Free(4, gItemInfoState.f24);
        gItemInfoState.f24 = ResourceHeap_Alloc(4, 0x100);
        gItemInfoState.f2 = Unit_BuildAbilityRows(0x20, gItemInfoState.f24, gItemInfoState.f14, &l.f);
        if (gItemInfoState.f2 <= 6) gItemInfoState.f1 = 1;
        else gItemInfoState.f1 = (gItemInfoState.f2 - 1) / 6 + 1;
        if (gItemInfoState.f10) ResourceHeap_Free(4, gItemInfoState.f10);
        gItemInfoState.f10 = ResourceHeap_Alloc(4, 0x80);
        MI_CpuFill8(gItemInfoState.f10, 0, 0x80);
        if (gItemInfoState.f18) ResourceHeap_Free(4, gItemInfoState.f18);
        gItemInfoState.f18 = ResourceHeap_Alloc(4, 0x80);
        i = 0;
        goto c4;
    b4:
        {
            o = gItemInfoState.f14;
            e8 = &gItemInfoState.f24[i];
            b = e8->b;
            a2 = gItemInfoState.f24[i].a;
            t = Unit_GetProperty(o, 6);
            gItemInfoState.f10[i] = Unit_GetAbilityProgressPointer(o, a2, b, t & 0xff, &gItemInfoState.f18[i], 0, 1);
        }
        i++;
    c4:
        if (i < gItemInfoState.f2) goto b4;
        i = 0;
        goto c5;
    b5:
        {
            idx = gItemInfoState.f0 * 6 + i;
            e8 = &gItemInfoState.f24[idx];
            if (idx < gItemInfoState.f2) {
                v = (u16)(e8->a + 0xbb8);
            } else {
                MenuText_ClearCachedMessage(&gItemInfoDetailTextHandles[i], r6 + i);
                goto n5;
            }
            switch (i) {
            case 0: x = data_02132c14[0x8c / 2]; y = data_02132c14[0x8e / 2]; break;
            case 1: x = data_02132c14[0x90 / 2]; y = data_02132c14[0x8e / 2]; break;
            case 2: x = data_02132c14[0x8c / 2]; y = data_02132c14[0x92 / 2]; break;
            case 3: x = data_02132c14[0x90 / 2]; y = data_02132c14[0x92 / 2]; break;
            case 4: x = data_02132c14[0x8c / 2]; y = data_02132c14[0x94 / 2]; break;
            case 5: x = data_02132c14[0x90 / 2]; y = data_02132c14[0x94 / 2]; break;
            }
            if (((B5 *)e8)->f == 0)
                MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[i], v, x, y, 3, r6 + i, 0);
            else
                MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[i], v, x, y, 3, r6 + i, 4);
        }
    n5:
        i++;
    c5:
        if (i < 6) goto b5;
        MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot6, vv, data_02132c14[0x88 / 2], data_02132c14[0x8a / 2], 3, r6 + 6, 0);
        break;
    }
    }
}
