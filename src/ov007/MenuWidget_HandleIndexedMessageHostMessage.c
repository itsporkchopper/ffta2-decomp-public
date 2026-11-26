#include "types.h"

typedef struct {
    u8 pad0[0x78];
    s32 c0 : 1;
    s32 c1 : 1;
    s32 c2 : 1;
    s32 c3 : 1;
    s32 c4 : 1;
    s32 c5 : 1;
    s32 c6 : 1;
    s32 c7 : 1;
    s32 crest : 24;
    u8 b7c, b7d, b7e, b7f;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 brest : 27;
    u8 b84, b85, b86, b87;
    u8 arr[0xd0 - 0x88];
    u32 d0, d4, d8, dc;
} S;

typedef struct {
    u32 kind;
    u32 f4;
    u32 f8;
} M;

extern S *data_ov007_02142968;
extern u8 gMenuWidgetMessageGroupLoadDescriptors[];
extern u8 gMenuWidgetAlternateMessageGroupLoadDescriptors[];
extern u32 func_ov007_02135ba8(u32 sel, void *a, u32 b);
extern u32 ResourceLoad_Start(void *a, u32 b, void *c);
extern void UiObj_SetRect(S *a, u32 b, u32 c, u32 d, u32 e);
extern u32 Stub_ReturnZero(S *a, u32 b);
extern void UiObj_ShowTree(S *a);
extern void func_020e5560(u32 a);
extern u32 func_ov007_02135928(S *a, u32 b, u32 c);
extern u32 func_ov007_02135a68(S *a, u32 b, u32 c);
extern s32 func_020e5490(u32 a);
extern void func_020e552c(u32 a);
extern void UiTextPanel_HideById(u32 a);
extern u32 func_020e5574(u32 a);
extern void UiObj_HideTree(S *a);
extern void func_020e605c(u32 a, u32 b);
extern void UiObj_Destroy(S *a);
extern void ResourceLoad_RequestDestroy(u32 a);

u32 MenuWidget_HandleIndexedMessageHostMessage(S *a, M *m)
{
    switch (m->kind) {
    case 1: {
        u8 *g = (u8 *)m->f4;
        u8 *tbl;
        u32 sz;
        u32 cnt;
        data_ov007_02142968 = a;
        a->b7c = 0x12;
        *(u32 *)((u8 *)a + 0x80) = 0;
        a->b87 = 0;
        a->b84 = g[0];
        a->b85 = 0;
        a->b86 = 0;
        a->d0 = 0;
        a->d4 = 0;
        a->d8 = 0;
        switch (a->b84) {
        case 0:
            tbl = gMenuWidgetMessageGroupLoadDescriptors;
            sz = 0x41;
            cnt = 2;
            break;
        case 1:
            tbl = gMenuWidgetAlternateMessageGroupLoadDescriptors;
            sz = 0x48;
            cnt = 2;
            break;
        }
        a->b85 = func_ov007_02135ba8(a->b84, a->arr, sz);
        a->dc = ResourceLoad_Start(tbl, cnt, a);
        UiObj_SetRect(a, 0, 0, 0x100, 0xc0);
        break;
    }
    case 7:
        UiObj_ShowTree(a);
        break;
    case 3: {
        u32 v;
        a->b87 = 0;
        if (a->d0 != 0) {
            func_020e5560(a->d0);
        }
        a->d0 = func_ov007_02135928(a, a->b84, a->b85);
        if (a->d4 != 0) {
            func_020e5560(a->d4);
        }
        v = a->arr[a->b86];
        switch (a->b84) {
        case 0:
            v = (u16)(v + 0xa7f8);
            break;
        case 1:
            v = (u16)(v + 0xa410);
            break;
        }
        a->d4 = func_ov007_02135a68(a, a->b84, v);
        if (a != 0) {
            a->c7 = 0;
        }
        break;
    }
    case 8:
        if (!a->b0) {
            u32 t = 1;
            if (a->d0 != 0) {
                if (func_020e5490(a->d0) == 0) {
                    t = 0;
                }
            }
            if (a->d4 != 0) {
                if (func_020e5490(a->d4) == 0) {
                    t = 0;
                }
            }
            a->b0 = t;
        }
        if (a->b1) {
            if (a->d0 != 0) {
                func_020e552c(a->d0);
            }
            if (a->d4 != 0) {
                func_020e552c(a->d4);
                UiTextPanel_HideById(0x20);
            }
            a->b1 = 0;
            a->d8 = 1;
        } else if (a->d8 != 0) {
            if (a->d0 != 0) {
                a->d0 = func_020e5574(a->d0);
            }
            if (a->d4 != 0) {
                a->d4 = func_020e5574(a->d4);
            }
            if (a->d0 == 0 && a->d4 == 0) {
                a->d8 = 0;
                UiObj_HideTree(a);
            }
        }
        break;
    case 14: {
        u16 *o = (u16 *)m->f8;
        switch (a->b84) {
        case 0:
            *o = 0x3a98;
            break;
        case 1:
            *o = 0x36b0;
            break;
        }
        *o = *o + a->arr[m->f4];
        break;
    }
    case 15:
        a->b86 = m->f4;
        if (a->d4 != 0) {
            u32 v = a->arr[a->b86];
            switch (a->b84) {
            case 0:
                v = (u16)(v + 0xa7f8);
                break;
            case 1:
                v = (u16)(v + 0xa410);
                break;
            }
            func_020e605c(a->d4, v);
        }
        break;
    case 17:
        if (a->b87 == 0) {
            a->b87 = 2;
        }
        break;
    case 4:
        if (a != 0) {
            a->c7 = 1;
        }
        break;
    case 6:
        a->b3 = 1;
        if (a->b4) {
            UiObj_Destroy(a);
            a->b4 = 0;
        }
        break;
    case 2:
        data_ov007_02142968 = 0;
        if (a->d0 != 0) {
            func_020e5560(a->d0);
            a->d0 = 0;
        }
        if (a->d4 != 0) {
            func_020e5560(a->d4);
            a->d4 = 0;
        }
        ResourceLoad_RequestDestroy(a->dc);
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
