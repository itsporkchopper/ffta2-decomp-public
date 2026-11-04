#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct {
    s16 x;
    s16 pad;
    s32 p4;
    s32 p8;
    void (*cb)(s32);
} C;

typedef struct {
    u8 pad[0x95c];
    u8 *lim;
} Gt;

typedef struct {
    u8 pad[8];
    u8 *g;
} Glob;

typedef struct {
    u8 pad[0xa0];
    u8 f0 : 1;
} T;

typedef struct {
    u8 pad[0xa1];
    u8 f0 : 1;
} T1;

extern struct { u8 pad[8]; u8 *g; } data_ov004_0213e0c8;
extern struct { volatile u32 value; } data_02131cc0;
extern struct { u32 value; } data_02131cc4;
extern struct { u32 value; } data_02131cd8;

extern u8 *func_020e89a0(void);
extern s32 func_0209179c(s32);
extern void func_02042534(s32, s32, s32);
extern s32 func_02098f2c(s32);
extern void func_02098edc(s32);
extern s32 func_02098ea4(s32);
extern void func_0209178c(s32, s32);
extern s32 func_02042268(s32);
extern void func_02091a9c(u32);
extern void func_020bd2fc(u32);
extern void func_020f1358(u32, s32);
extern s32 func_020bd290(s32);
extern s32 func_ov004_021392c0(C *, u32);
extern void func_02042460(s32, s32);
extern void func_0201e698(C *, u32, s32, s32, s32, s32, s32);
extern void func_02042588(s32);
extern void func_ov004_02139314(s32);


void func_ov004_0213bf1c(C *a)
{
    s32 x;
    s32 found = 0;
    s32 i;
    u8 *tbl;
    u8 *lim;
    u32 h;
    u16 spare;
    h = found;
    lim = *(u8 **)(data_ov004_0213e0c8.g + 0x95c);
    tbl = func_020e89a0();

    i = 0;
    goto c1;
b1:
    if (*(s8 *)(data_ov004_0213e0c8.g + i + 0xd64) != 0) {
        found = 1;
        goto out1;
    }
    i++;
c1:
    if (i < 10) goto b1;
out1:
    if (found) {
        s32 r = func_0209179c(0);
        if (r != 0) {
            func_02042534(r, 0x1e, 0);
            a->cb(0x1e);
w1:
            if (func_02098f2c(0) == 0) {
                a->cb(1);
                goto w1;
            }
        }
        func_02098edc(0);
        h = func_02098ea4(0x2f);
        func_0209178c(0, h);
w2:
        if (func_02042268(h) == 0) {
            a->cb(1);
            goto w2;
        }
    }
    i = 0;
    goto c2;
b2:
    {
        u8 *g2 = data_ov004_0213e0c8.g;
        if (*(s8 *)(g2 + i + 0xd64) != 0) {
            u32 v;
            switch (i) {
            case 0: tbl[0xa0] |= 0x2; break;
            case 1: tbl[0xa0] |= 0x4; break;
            case 2: tbl[0xa0] |= 0x8; break;
            case 3: tbl[0xa0] |= 0x10; break;
            case 4: tbl[0xa0] |= 0x20; break;
            case 5: tbl[0xa0] |= 0x40; break;
            case 6: tbl[0xa0] |= 0x80; break;
            case 7: ((T1 *)tbl)->f0 = 1; break;
            case 8: tbl[0xa1] |= 0x2; break;
            case 9: tbl[0xa1] |= 0x4; break;
            }
            spare = 0;
            v = 0xac2f;
            switch (lim[1]) {
            case 2:
                *(u8 *)(data_ov004_0213e0c8.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x8;
                data_02131cc0.value = 0x1be2;
                break;
            case 3:
                *(u8 *)(data_ov004_0213e0c8.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x10;
                data_02131cc0.value = 0x1be3;
                break;
            case 4:
                *(u8 *)(data_ov004_0213e0c8.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x20;
                data_02131cc0.value = 0x1be4;
                break;
            case 5:
                *(u8 *)(data_ov004_0213e0c8.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x40;
                data_02131cc0.value = 0x1be5;
                break;
            case 6:
                *(u8 *)(data_ov004_0213e0c8.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x80;
                data_02131cc0.value = 0x1be6;
                break;
            case 7:
                *(u8 *)(data_ov004_0213e0c8.g + 0x8d9d) = 1;
                ((T *)tbl)->f0 = 1;
                data_02131cc0.value = 0x1be7;
                break;
            case 9:
                func_02091a9c(*(u16 *)(lim + 2));
                data_02131cc0.value = 0x1be8;
                func_020bd2fc(*(u16 *)(lim + 2));
                v = 0xac30;
                break;
            case 8:
                func_02091a9c(*(u16 *)(lim + 2));
                data_02131cc0.value = 0x1bea;
                func_020f1358(*(u16 *)(lim + 2), 1);
                spare = *(u16 *)(lim + 2);
                v = 0xac31;
                break;
            case 10: {
                u32 amount = *(u16 *)(lim + 2);
                data_02131cd8.value = amount;
                data_02131cc0.value = 0x1be9;
                func_020bd290(amount);
                v = 0xac30;
                break;
            }
            }
            data_02131cc4.value = i + 0x1bd8;
            x = func_ov004_021392c0(a, spare);
            if (h != 0) {
                func_02042534(h, 0, 0x64);
                func_02042460(h, 0);
            }
            func_0201e698(a, (u16)v, 0x40, 1, 0, 0, 0);
            if (h != 0) {
                func_02042534(h, 8, 0);
                a->cb(8);
                func_02042588(h);
                a->cb(0x10);
            }
            func_ov004_02139314(x);
        }
    }
    i++;
    lim += 4;
c2:
    if (i < 10) goto b2;
    if (found == 0) return;
    {
        s32 r = func_0209179c(0);
        if (r != 0) {
            func_02042534(r, 0x1e, 0);
            a->cb(0x1e);
w3:
            if (func_02098f2c(0) == 0) {
                a->cb(1);
                goto w3;
            }
        }
        func_02098edc(0);
        h = func_02098ea4(0x29);
        func_0209178c(0, h);
w4:
        if (func_02042268(h) == 0) {
            a->cb(1);
            goto w4;
        }
        func_02042534(h, 0, 0x64);
        func_02042460(h, 0);
    }
}
