#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct {
    u8 pad0[0x28];
    u32 w28;
    u8 pad2c[0x9a8 - 0x2c];
    u8 v[4];
    u8 pad9ac[0xd91 - 0x9ac];
    s8 c[5];
} H;
typedef struct { u32 a; u32 b; H *d; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 w[2]; u32 a : 22; u32 f : 1; } F;
extern s8 data_021318a6;
extern u8 *func_020b1084(u8 *, u32, int, u8 *);
extern void func_020b278c(u8 *, int, int, int, int);
extern void func_020b27c4(u8 *, int);
extern void func_020b25c8(u8 *);
extern int func_020b27f8(u8 *, int);
extern u8 *func_020b1888(u8 *, int);
extern void func_020afb64(u8 *, int);
extern int func_020cad30(int);
extern F *func_020afe8c(u8 *, int);
extern int func_020afe10(u8 *);
extern void func_020b0b70(F *);
extern void func_020b0b68(F *, int);
extern int func_020e88e8(int);


#pragma opt_strength_reduction off
int func_ov004_02138288(u8 *obj, int *arg)
{
    int k = *arg;
    switch (k) {
    case 1: {
        u8 *r;
        u32 v = data_ov004_0213e0c8.d->w28;
        if (obj == 0) {
            r = 0;
        } else {
            r = func_020b1084(obj + 0x24, v, 1, obj);
        }
        func_020b278c(obj, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 10));
        func_020afb64(func_020b1888(obj + 0x24, 0x14), 0);
        func_020b27c4(obj, 0x64);
        func_020b25c8(obj);
        break;
    }
    case 8: {
        u8 *rv = func_020b1888(obj + 0x24, 0);
        int i, flag;
        i = 0;
        goto c1;
b1:
        flag = func_020cad30(i + 1) != 0 ? 1 : 0;
        {
            F *q = func_020afe8c(rv, i);
            func_020b0b70(q);
            q->f = flag;
        }
        i++;
c1:
        if (i < func_020afe10(rv)) goto b1;
        i = 0;
        goto c2;
b2:
        {
            s8 *qq = data_ov004_0213e0c8.d->c;
            int c = qq[i];
            if (c != 0) {
                F *q = func_020afe8c(rv, c - 1);
                int v;
                if (func_020e88e8(c) == 0x20) {
                    if (data_021318a6 == c) v = data_ov004_0213e0c8.d->v[3];
                    else v = data_ov004_0213e0c8.d->v[2];
                } else {
                    if (data_021318a6 == c) v = data_ov004_0213e0c8.d->v[1];
                    else v = data_ov004_0213e0c8.d->v[0];
                }
                func_020b0b68(q, v);
            }
        }
        i++;
c2:
        if (i < 5) goto b2;
        break;
    }
    default:
        return func_020b27f8(obj, 0);
    }
    return 0;
}
