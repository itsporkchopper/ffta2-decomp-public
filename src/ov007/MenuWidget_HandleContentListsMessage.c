#include "types.h"

typedef struct Cfg { u8 pad[4]; s16 f4; s16 f6; u16 f8; u16 fa; } Cfg;

typedef struct Q {
    u8 pad0[0x7c];
    u8 *f7c;
    u32 f80_0 : 1;
    u32 f80_rest : 31;
    u8 pad84[0xa8 - 0x84];
} Q;

typedef struct O {
    u8 pad0[0x7c];
    u8 f7c;
    u8 pad7d[3];
    s32 f80_0 : 1;
    s32 f80_1 : 1;
    s32 f80_2 : 1;
    s32 f80_3 : 1;
    s32 f80_4 : 1;
    s32 f80_5 : 1;
    u32 f80_rest : 26;
    u8 f84;
    u8 f85;
    u8 f86;
    u8 f87;
    u8 pad88[0x1d0 - 0x88];
    u16 f1d0;
    u16 f1d2;
    u8 f1d4;
    u8 f1d5;
    u8 pad1d6[0x2e8 - 0x1d6];
    void *f2e8;
    u32 f2ec_0 : 1;
    s32 f2ec_1 : 1;
    s32 f2ec_2 : 1;
    s32 f2ec_3 : 1;
    s32 f2ec_4 : 1;
    s32 f2ec_5 : 1;
    u32 f2ec_rest : 26;
    u8 pad2f0[0x309 - 0x2f0];
    u8 f309;
    u8 f30a;
    u8 pad30b[0x3f0 - 0x30b];
    u8 *f3f0;
    u8 pad3f4[0x3fc - 0x3f4];
    void *f3fc;
    void *f400;
    void *f404;
} O;

typedef struct Ev { u32 f0; u32 f4; } Ev;
typedef struct D { u8 f0; u8 pad1[3]; u16 f4; } D;

typedef struct { u16 h[8]; } Arr;

typedef struct L {
    u8 b[2];
    u16 h[2];
    Arr arr;
    u16 pad;
    struct { u8 a; u8 b; u8 pad[2]; u32 w; } buf[4];
    struct { u8 a; u8 b; u8 pad[2]; u32 w; } m;
    u8 rest[0x18];
} L;

extern u8 data_ov007_0214260c[];
extern u8 gMenuWidgetListRowVisibilityGroup0Storage[];
extern u8 data_ov007_02142970[];
extern u16 data_ov007_021426dc[];

extern void MI_CpuFill8(void *, u32, u32);
extern void func_020b18dc(void *, u32);
extern void *func_020f86fc(void);
extern void *func_0210649c(void);
extern void *ClanPub_GetResource(void);
extern void *UiElements_BuildFromLayout(void *a, void *b, u32 c, void *d);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern u32 *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void func_ov007_0213b2e4(void *, void *);
extern u8 func_ov007_02136894(u32, void *, void *, u32);
extern u32 Mem_AllocFromHeap(u32, u32, u32, u32);
extern void Mem_Free(void *);
extern void *ResourceLoad_Start(void *, u32, void *);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_Show(u32, u32, u32, u32);
extern void MenuWidget_RefreshContentLists(void *);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern u32 func_ov007_021355f0(void);
extern u32 MenuWidget_CreateTextRow(u32, u32, u32);
extern void MenuWidget_SetAttachedTextRowVisibility(void *, u32);
extern void HitRects_Register(void *);
extern void func_ov007_02139808(void *, u32);
extern void UiObj_HideTree(void *);
extern void UiElement_UpdateImagePolygonIds(void *);
extern void MenuWidget_HandleListFocusInput(void *);
extern void func_020b3be0(void *, u32, u32, u32);
extern void HitRects_Unregister(void *);
extern void MenuWidget_CloseTree(void *);
extern void Sound_PlayMenuEffect(u32);
extern void UiTextPanel_HideById(u32);
extern void UiObj_Destroy(void *);
extern void MenuWidget_Destroy(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern u32 Stub_ReturnZero(void *, u32);

static inline void fr(void *p) { if (p != 0) Mem_Free(p); }

#pragma opt_strength_reduction off
u32 MenuWidget_HandleContentListsMessage(O *o, Ev *ev)
{
    struct { u8 a; u8 b; u8 pad[2]; u32 w; } m[4];
    struct { u8 a; u8 b; u8 pad[2]; u32 w; } buf[4];
    u16 arr[8];
    u16 lh[2];
    u8 lb[2];
    switch (ev->f0) {
    case 1: {
        void *v;
        u32 i;
        D *d;
        Cfg *c;
        u8 cnt;
        lh[0] = *(u16 *)(data_ov007_0214260c + 0xca);
        lh[1] = *(u16 *)(data_ov007_0214260c + 0xcc);
        lb[0] = gMenuWidgetListRowVisibilityGroup0Storage[0x3ce];
        lb[1] = gMenuWidgetListRowVisibilityGroup0Storage[0x3cf];
        cnt = 0;
        d = (D *)ev->f4;
        MI_CpuFill8((u8 *)o + 0x3e4, cnt, 0x10);
        MI_CpuFill8((u8 *)o + 0x3f4, cnt, 4);
        if (o != 0) {
            func_020b18dc((u8 *)o + 0x24, cnt);
        }
        switch (data_ov007_02142970[0]) {
        case 0:
            v = func_020f86fc();
            break;
        case 1:
            v = func_0210649c();
            break;
        case 2:
            v = ClanPub_GetResource();
            break;
        default:
            v = 0;
            break;
        }
        if (o == 0) c = 0;
        else c = UiElements_BuildFromLayout((u8 *)o + 0x24, v, 2, o);
        UiObj_SetRect(o, c->f4, c->f6, c->f8, c->fa);
        UiElement_FindById((u8 *)o + 0x24, 0x15)[2] &= ~0x400000;
        i = 0;
        goto lc;
    lb1:
        {
            void *r = UiElement_FindById((u8 *)o + 0x24, lh[i]);
            u32 fl = 0;
            if (d->f0 == 0) {
                fl = 0;
                if (lb[i] == data_ov007_02142970[1]) {
                    fl = 1;
                }
            }
            UiElement_SetVisibleWithChildren(r, (u8)fl);
        }
        i++;
    lc:
        if (i < 2) goto lb1;
        o->f7c = 6;
        *(u32 *)((u8 *)o + 0x80) = 0;
        *(u32 *)((u8 *)o + 0x2ec) = 0;
        o->f2ec_5 = 0;
        o->f3fc = 0;
        func_ov007_0213b2e4(o, d);
        o->f1d5 = 0x61;
        o->f1d4 = 0x62;
        o->f1d2 = 0x23de;
        o->f1d0 = 0xffff;
        switch (o->f86) {
        case 1:
        case 2:
        case 6:
            o->f1d0 = 0x23da;
            break;
        case 4:
        case 5:
            o->f1d0 = 0x23db;
            break;
        }
        o->f85 = 0;
        o->f2ec_1 = 1;
        o->f2ec_2 = 0;
        if (o->f84 == 1) {
            o->f2e8 = 0;
            cnt = func_ov007_02136894(d->f4, m, buf, 4);
        } else {
            switch (o->f86) {
            case 0:
            case 7:
                o->f2e8 = 0;
                break;
            default:
                o->f2e8 = (void *)Mem_AllocFromHeap(5, 0x300, 5, 0);
                break;
            }
            m[0].a = 0xb;
            m[0].b = 0xff;
            m[0].w = 5;
            cnt++;
        }
        o->f400 = ResourceLoad_Start(m, cnt, o);
        if (o->f404 == 0) {
            o->f404 = o->f400;
        }
        break;
    }
    case 7: {
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        if (o->f1d2 != 0xffff) {
            UiTextPanel_Show(0, o->f1d5, o->f1d2, 0);
        }
        MenuWidget_RefreshContentLists(o);
        *(Arr *)arr = *(Arr *)data_ov007_021426dc;
        UiObj_ConfigureTransitions(o, arr);
        UiObj_ShowTree(o);
        break;
    }
    case 3:
        if (data_ov007_02142970[0] == 2 && func_ov007_021355f0() != 0) {
            o->f3fc = (void *)MenuWidget_CreateTextRow((u8)(o->f309 - 1), 0x4310, 0);
            if (o->f30a == 0xff) {
                MenuWidget_SetAttachedTextRowVisibility(o, 1);
            }
        }
        if (o->f30a == 0xff) {
            o->f30a = 0;
        }
        break;
    case 5:
        if (o->f84 == 1) {
            HitRects_Register((u8 *)o + 0x8c);
        }
        o->f80_0 = 1;
        break;
    case 8: {
        u32 v = 1;
        if (!o->f80_0) {
            v = 0;
        } else if (!o->f2ec_1) {
            v = 0;
        } else if (o->f87 != 3) {
            v = 0;
        }
        func_ov007_02139808(o, v);
        if (o->f80_1) {
            UiObj_HideTree(o);
            o->f80_1 = 0;
        }
        break;
    }
    case 10:
        if (data_ov007_02142970[0] != 2 && o->f3f0 != 0) {
            Q *q = (Q *)o->f3f0;
            UiElement_UpdateImagePolygonIds(UiElement_FindById((q ? q->f7c : 0) + 0x24, 0));
        }
        break;
    case 12:
        if (!o->f80_5 && o->f80_0 && o->f85 == 0 && o->f87 == 3) {
            MenuWidget_HandleListFocusInput(o);
        }
        break;
    case 13:
        if (o->f84 == 1) {
            switch (ev->f4) {
            case 0x8000:
                if (o->f2ec_4 && o->f2ec_2 && o->f3fc != 0) {
                    o->f2ec_4 = 0;
                    MenuWidget_SetAttachedTextRowVisibility(o, 0);
                }
                o->f85 = 6;
                break;
            case 0x8001:
                if (o->f2ec_2) {
                    s16 *p;
                    s32 r;
                    o->f2ec_4 = 1;
                    p = (s16 *)o->f3f0;
                    if (p == 0) {
                        r = 0;
                    } else {
                        r = p[0x9e / 2] * (p[0xa6 / 2] + p[0xa4 / 2]) + (p[0xa8 / 2] + p[0xa2 / 2]);
                    }
                    func_020b3be0(p, 0, r, 1);
                    if (o->f3f0 != 0) {
                        o->f3f0[0xb9] = 8;
                    }
                } else {
                    if (o->f3f0 != 0) {
                        o->f3f0[0xb9] = 1;
                    }
                    o->f85 = 7;
                }
                break;
            case 0x8002:
                o->f85 = 2;
                break;
            }
        }
        break;
    case 4:
        HitRects_Unregister((u8 *)o + 0x8c);
        if (o->f3fc != 0) {
            MenuWidget_CloseTree(o->f3fc);
        }
        if (o->f84 != 1 && !o->f2ec_3) {
            Sound_PlayMenuEffect(4);
        }
        UiTextPanel_HideById(o->f1d5);
        break;
    case 6:
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        o->f80_3 = 1;
        if (o->f80_4) {
            UiObj_Destroy(o);
        }
        break;
    case 2:
        if (o->f3fc != 0) {
            MenuWidget_Destroy(o->f3fc);
            o->f3fc = 0;
        }
        if (o->f400 != 0) {
            ResourceLoad_RequestDestroy(o->f400);
            o->f400 = 0;
        }
        if (o->f2e8 != 0) {
            fr(o->f2e8);
            o->f2e8 = 0;
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
