#include "types.h"

typedef struct {
    struct { s32 f0; u8 pad[0x2c]; } e[9];
    s32 f1b0, f1b4, f1b8, f1bc, f1c0;
    u8 pad[0x76d - 0x1c4];
    u8 f76d;
    u8 pad2[0x864 - 0x76e];
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1;
} T510;
/* Lead only: [3] is the gap to the next label, not the object's size
   (T510 reaches 0x864; func_020a6fd4 reads 0x6c0). Do not register a
   match that depends on this size. */
extern u32 data_02130510[3];


typedef struct {
    s16 f0; s16 f2; u8 pad[0x10]; s32 f14; u8 pad2[0x14]; u32 f2c; u32 f30; s32 f34; s32 f38; s32 f3c; void *f40; void *f44;
} T74;
extern u32 data_02130174[];


typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; u8 pad[0x28]; s32 f38; } Tac;
extern u32 data_0211d2ac[];

extern u8 data_0211d2b4[], data_0211d2b8[];

extern s32 func_02057344(s32 a);
extern s32 func_02057330(s32 a);
extern void func_020af650(s32 a, s32 b);
extern void func_020af750(u32 *a);
extern void func_020af478(s32 a, s32 b);
extern void func_020af508(u32 *a);
extern void func_020af564(s32 a, s32 b);
extern void func_020af5f4(void *a);
extern void func_020af528(void);
extern void func_020af614(void);
extern void func_020a88d8(void);
extern void func_020a90f8(s32 a);
extern void func_020a6ce8(s32 a, s32 b);
extern s32 func_02084af8(s32 a, s32 b, s32 c);
extern s32 func_02084a98(s32 a);
extern void func_02084d38(s32 a);
extern void func_020040c8(s32 a);
extern void func_020040e8(s32 a);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_020a934c(void);
extern s32 func_020aa05c(void);
extern void func_020aa068(void);
extern void func_020aa18c(void);
extern void func_020aa2b8(void);
extern void *func_020a5b6c(void *a);
extern void func_020a5c04(void *);
extern s32 func_020a5c70(void *);
extern void *func_02086094(s32 a, s32 b);
extern void func_0208610c(void *a);
extern void func_020adf88(void);
extern void func_020883f4(s32 a, s32 b, s32 c);
extern s32 func_020bb9e0(s32 a, s32 b, u32 *c, s32 d);
extern void func_020ae200(u32 a);
extern s32 func_020ae6a0(void *a, void *b);
extern void func_020aa964(void);

#pragma opt_strength_reduction off
#pragma opt_propagation off
void func_020aa33c(void)
{
    u32 arr[6];
    u32 x4;
    u32 x0;
    s32 i;
    s32 r4;
    s32 t;
    void *entry;

    if (((T510 *)data_02130510)->b6 == 1 && ((T510 *)data_02130510)->b8 == 0 && ((T74 *)data_02130174)->f14 != 9) return;
    if (((T74 *)data_02130174)->f14 == 10) return;
    switch (((T74 *)data_02130174)->f14) {
    case 1:
        ((T74 *)data_02130174)->f2 += 2;
        if (((T74 *)data_02130174)->f2 < 0) return;
        ((T74 *)data_02130174)->f2 = 0;
        if (func_02057344(((Tac *)data_0211d2ac)->fc) == 1) return;
        x4 = ((Tac *)data_0211d2ac)->fc;
        func_020af650(1, 0);
        func_020af750(&x4);
        return;
    case 2:
        ((T74 *)data_02130174)->f0 -= 4;
        if (((T74 *)data_02130174)->f0 > 0) return;
        ((T74 *)data_02130174)->f0 = 0;
        t = ((T74 *)data_02130174)->f30;
        ((T74 *)data_02130174)->f30 = t + 1;
        if ((u32)t <= 0x14) return;
        ((T74 *)data_02130174)->f30 = 0;
        ((T74 *)data_02130174)->f0 = 0x100;
        ((T74 *)data_02130174)->f14 = 3;
        return;
    case 3:
        ((T74 *)data_02130174)->f0 -= 0xc;
        if (((T74 *)data_02130174)->f0 > 0) return;
        r4 = func_02057330(((Tac *)data_0211d2ac)->f8);
        ((T74 *)data_02130174)->f0 = 0;
        if (func_02057344(((Tac *)data_0211d2ac)->f8) == 1) return;
        x0 = ((Tac *)data_0211d2ac)->f8;
        func_020af478(1, r4);
        func_020af508(&x0);
        return;
    case 5:
        r4 = ((T74 *)data_02130174)->f2;
        if (r4 != 0) {
            {
                s32 pos;
                pos = 0x1000 - (s32)((u32)r4 << 6);
                ((T510 *)data_02130510)->f1b8 = pos;
                ((T510 *)data_02130510)->f1c0 = -pos;
            }
            ((T74 *)data_02130174)->f2 = r4 + 1;
            if (((T74 *)data_02130174)->f2 > 0) ((T74 *)data_02130174)->f2 = 0;
        } else {
            t = 0x1000;
            ((T510 *)data_02130510)->f1b8 = t;
            ((T510 *)data_02130510)->f1c0 = -t;
        }
        return;
    case 7:
        func_020a88d8();
        func_020a90f8(0);
        func_020a6ce8(((T510 *)data_02130510)->e[4].f0, 0);
        return;
    case 10:
        func_020a88d8();
        return;
    case 13:
        break;
    case 9:
    case 11:
        if (((Tac *)data_0211d2ac)->f38 != 0) {
            ((T74 *)data_02130174)->f38 = func_02084af8(5, 0xe, 1);
            ((T74 *)data_02130174)->f3c = func_02084af8(5, 0xf, 1);
            ((Tac *)data_0211d2ac)->f38 = 0;
        }
        if (((T74 *)data_02130174)->f38 != 0) {
            if (func_02084a98(0xe) != 2) return;
        }
        if (((T74 *)data_02130174)->f3c != 0) {
            if (func_02084a98(0xf) != 2) return;
        }
        t = ((T74 *)data_02130174)->f34;
        if (t == 0) {
            r4 = ((T74 *)data_02130174)->f2c;
            ((T74 *)data_02130174)->f2c = r4 + 1;
            if (r4 == 1) {
                func_020040c8(4);
                func_02009594((void *)0x6840000, 0, 0x20000);
                func_020040e8(4);
                func_020a934c();
                return;
            }
        }
        if (t == 0 && ((T74 *)data_02130174)->f2c > 1) {
            if (func_020aa05c() == 0) return;
            ((T74 *)data_02130174)->f34 = 1;
            func_020aa068();
            func_020af528();
            func_020af614();
            func_020aa18c();
            func_020aa2b8();
            i = 0;
            goto c1;
        b1:
            if ((entry = func_020a5b6c((void *)((T510 *)data_02130510)->e[i].f0)) != 0) func_020a5c04(entry);
            i++;
        c1:
            if (i < 9) goto b1;
            if (((Tac *)data_0211d2ac)->f8 != -1) {
                r4 = func_02057330(((Tac *)data_0211d2ac)->f8);
                func_020af508((u32 *)data_0211d2b4);
                func_020af478(1, r4);
            }
            if (((Tac *)data_0211d2ac)->fc != -1) {
                func_020af750((u32 *)data_0211d2b8);
                func_020af650(1, 0);
            }
            if (((Tac *)data_0211d2ac)->f0 != -1) {
                r4 = func_02057330(((Tac *)data_0211d2ac)->f0);
                func_020af5f4(data_0211d2b4 - 8);
                func_020af564(1, r4);
            }
            if (((T74 *)data_02130174)->f38 != 0) {
                func_02084d38(0xe);
                ((T74 *)data_02130174)->f38 = 0;
            }
            if (((T74 *)data_02130174)->f3c == 0) return;
            func_02084d38(0xf);
            ((T74 *)data_02130174)->f3c = 0;
            return;
        }
        if (t == 0) return;
        i = 0;
        goto c2;
    b2:
        if ((entry = func_020a5b6c((void *)((T510 *)data_02130510)->e[i].f0)) != 0) {
            if (func_020a5c70(entry) == 0) goto d2;
        }
        i++;
    c2:
        if (i < 9) goto b2;
    d2:
        if (i != 9) return;
        if (((T510 *)data_02130510)->f76d == 1) {
            if (((T74 *)data_02130174)->f40 == 0 && ((T74 *)data_02130174)->f44 == 0) {
                ((T74 *)data_02130174)->f40 = func_02086094(5, 0xf00);
                ((T74 *)data_02130174)->f44 = func_02086094(5, 0xc0);
                func_020adf88();
                func_020883f4(2, 2 - 6, 0);
                func_020bb9e0(2, 0, arr, 6);
                i = 0;
                goto c3;
            b3:
                if (arr[i] != 0) func_020ae200(arr[i]);
                i++;
            c3:
                if (i < 6) goto b3;
            }
            if (func_020ae6a0(((T74 *)data_02130174)->f40, ((T74 *)data_02130174)->f44) == 0) return;
            func_0208610c(((T74 *)data_02130174)->f40);
            ((T74 *)data_02130174)->f40 = 0;
            func_0208610c(((T74 *)data_02130174)->f44);
            ((T74 *)data_02130174)->f44 = 0;
        }
        ((T74 *)data_02130174)->f14 = 7;
        func_020a90f8(1);
        func_020aa964();
        ((T74 *)data_02130174)->f34 = 0;
        ((Tac *)data_0211d2ac)->f38 = 1;
        return;
    }
}
