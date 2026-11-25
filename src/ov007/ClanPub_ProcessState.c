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
    u8 pada0[0xa4 - 0xa0];
    u32 fa4;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 b7 : 1;
    s32 b8 : 1;
    s32 padaa : 23;
    u8 padac[0x2c0 - 0xac];
    u32 f2c0;
    u32 f2c4;
    u32 f2c8;
    u32 f2cc;
    u32 f2d0;
} S;

typedef struct B4 { u8 t; u8 p; u16 v; } B4;

extern S *gClanPubWindow;

extern BOOL MenuWidget_IsReady(u32 a);
extern void func_020894f8(u32 a);
extern BOOL func_0208a3c8(void);
extern void func_ov007_0213450c(S *a);
extern void func_ov007_02134468(S *a, u32 b);
extern BOOL SaveData_GetFlag(u32 a);
extern void SaveData_SetFlag(u32 a, u32 b);
extern BOOL func_ov007_02133fdc(S *a);
extern void func_ov007_0213413c(S *a, u32 b);
extern BOOL func_ov007_0213dca8(u32 a, B4 *b);
extern void func_ov007_0213416c(S *a);
extern void func_ov007_0213dd40(u32 a, u32 b);
extern void func_ov007_02134040(S *a);
extern void func_ov007_021340a4(S *a);
extern BOOL func_020f5230(u32 a);
extern u32 func_ov007_02133f74(S *a, s32 i);
extern BOOL func_020e5540(u32 a);
extern void func_020e5560(u32 a);
extern void func_ov007_02134a88(S *a);
extern u32 MenuWidget_DestroyIfClosed(u32 a);
extern BOOL func_020cba64(void);
extern BOOL func_02047768(void);
extern void func_ov007_0213dd8c(u32 a, u32 b);
extern u32 func_ov007_0213dc44(u32 a);
extern BOOL func_02089508(void);
extern BOOL func_0208a5bc(void);
extern void UiObj_HideTree(S *a);

u32 ClanPub_ProcessState(S *a)
{
    B4 b;
    u32 next;
    u32 r4;
    u32 t;
    switch (a->f7c) {
    case 2:
        if (MenuWidget_IsReady(a->f2c4) == 0) {
            break;
        }
        if (a->b5 == 0) {
            func_020894f8(0xc);
        }
        return a->b4 != 0 ? 9 : 4;
    case 3:
        if (func_0208a3c8() == 0) {
            break;
        }
        func_ov007_0213450c(a);
        gClanPubWindow->b1 = 1;
        func_ov007_02134468(a, 0);
        return 0xf;
    case 4:
        if (MenuWidget_IsReady(a->f2c8) == 0) {
            break;
        }
        if (SaveData_GetFlag(0x7a1) == 0) {
            a->f7d = 1;
            SaveData_SetFlag(0x7a1, 1);
            return 0xc;
        }
        if (SaveData_GetFlag(0x7a3) == 0 && func_ov007_02133fdc(a) != 0) {
            a->f7d = 3;
            SaveData_SetFlag(0x7a3, 1);
            return 0xc;
        }
        return 5;
    case 5:
        if (MenuWidget_IsReady(a->f2c8) == 0) {
            break;
        }
        func_ov007_0213413c(a, 1);
        if (func_ov007_0213dca8(a->f2c8, &b) == 0) {
            func_ov007_0213416c(a);
            break;
        }
        t = b.t;
        a->f7e = t;
        switch (t) {
        case 1:
        case 2:
            func_ov007_0213dd40(a->f2c8, 0);
            a->b3 = 0;
            return 6;
        case 6:
            a->idx = b.v;
            func_ov007_02134040(a);
            func_ov007_021340a4(a);
            break;
        case 7:
            a->idx = b.v;
            r4 = 1;
            func_ov007_0213dd40(a->f2c8, 0);
            a->b3 = 0;
            if (func_020f5230(a->ids[a->idx]) != 0) {
                r4 = 0;
            } else if (func_ov007_02133f74(a, a->idx) == 0) {
                r4 = 0;
            }
            return r4 != 0 ? 8 : 6;
        }
        break;
    case 6:
        if (a->f2d0 == 0) {
            break;
        }
        if (func_020e5540(a->f2d0) == 0) {
            break;
        }
        func_020e5560(a->f2d0);
        a->f2d0 = 0;
        switch (a->f7e) {
        case 1:
            if (a->b6 != 0) {
                func_ov007_02134a88(a);
                return 0xe;
            }
            if (func_ov007_02133fdc(a) != 0) {
                if (a->fa4 == 0) {
                    a->b6 = 1;
                    a->f7f = 0xa;
                    return 7;
                }
            }
            break;
        case 2:
            if (a->fa4 == 0) {
                func_ov007_02134468(a, 1);
                return 0xe;
            }
            break;
        case 7:
            break;
        }
        func_ov007_0213dd40(a->f2c8, 1);
        return 5;
    case 7:
        if (a->f7f != 0) {
            a->f7f--;
        }
        if (a->f7f == 0 && a->f7e == 1) {
            if (a->b6 != 0) {
                return 6;
            }
        }
        break;
    case 8:
        a->f2c8 = MenuWidget_DestroyIfClosed(a->f2c8);
        if (a->f2c8 == 0) {
            return 0xa;
        }
        break;
    case 9:
        if (a->b8 != 0) {
            return 0xa;
        }
        break;
    case 10:
        if (a->b0 != 0) {
            if (func_020cba64() == 0) {
                break;
            }
        }
        if (MenuWidget_IsReady(a->f2c0) == 0) {
            break;
        }
        if (SaveData_GetFlag(0x7a2) != 0) {
            return 3;
        }
        a->f7d = 2;
        SaveData_SetFlag(0x7a2, 1);
        return 0xc;
    case 11:
        a->f2c0 = MenuWidget_DestroyIfClosed(a->f2c0);
        if (a->f2c0 == 0) {
            return a->b1 != 0 ? 0xf : 4;
        }
        break;
    case 12:
        next = 0xffff;
        switch (a->f7d) {
        case 1:
            if (a->b5 != 0) {
                if (a->f7f == 0) {
                    goto set7;
                }
                a->f7f--;
                goto end12;
            }
            if (func_02047768() == 0) {
                goto end12;
            }
set7:
            next = 0xb007;
            goto end12;
        case 2:
            if (a->f7f != 0) {
                a->f7f--;
            } else {
                next = 0xb008;
            }
            break;
        case 3:
            if (a->f7f != 0) {
                a->f7f--;
            } else {
                next = 0xb009;
            }
            break;
        }
end12:
        if (next != 0xffff) {
            if (a->f2c8 != 0) {
                func_ov007_0213dd8c(a->f2c8, 0);
            }
            a->f2cc = func_ov007_0213dc44(next);
            return 0xd;
        }
        break;
    case 13:
        a->f2cc = MenuWidget_DestroyIfClosed(a->f2cc);
        if (a->f2cc == 0) {
            if (a->f2c8 != 0) {
                func_ov007_0213dd8c(a->f2c8, 1);
            }
            switch (a->f7d) {
            case 1:
                func_ov007_0213dd40(a->f2c8, 1);
                return 5;
            case 2:
                return 3;
            case 3:
                func_ov007_0213dd40(a->f2c8, 1);
                return 5;
            }
        }
        break;
    case 14:
        if (func_02089508() != 0) {
            if (a->b5 == 0) {
                break;
            }
        }
        return 0xf;
    case 15:
        a->f2c0 = MenuWidget_DestroyIfClosed(a->f2c0);
        a->f2c8 = MenuWidget_DestroyIfClosed(a->f2c8);
        a->f2c4 = MenuWidget_DestroyIfClosed(a->f2c4);
        if (func_0208a5bc() == 0) {
            break;
        }
        if (a->f2c0 == 0 && a->f2c8 == 0 && a->f2c4 == 0) {
            UiObj_HideTree(a);
        }
        break;
    }
    return 0;
}
