#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct { s32 a; s32 pad[4]; s32 b; } E;
typedef struct { u8 pad0[0x9a0]; s32 f9a0; u8 pad1[0xa58 - 0x9a4]; E ents[32]; } D0;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct { u8 pad0[0x9a0]; s32 f9a0; u8 pad1[0xd58 - 0x9a4]; s32 d58; s32 d5c; u8 pad2[0xd84 - 0xd60]; s32 d84; } D;
typedef struct { u8 *p; u32 b; D *d; } G;

extern G data_ov004_0213e0c8;
extern void func_ov004_0213d264(void);
extern void func_ov004_021339a4(s32);
extern void func_0201dcf4(s32);
extern void func_0201dd54(s32);
extern void func_020e7e38(s32);
extern s32 func_ov004_0213c99c(C *, s32, s32);
extern void func_02027e44(s32);
extern void func_ov004_0213a468(C *);
extern void func_ov004_0213d1d0(void);

s32 func_ov004_0213cb64(C *a, u32 keys)
{
    s32 r;
    s32 i;
    if (!(keys & 8)) return 0;
    func_ov004_0213d264();
    func_ov004_021339a4(1);
    data_ov004_0213e0c8.d->f9a0 = 1;
    func_0201dcf4(data_ov004_0213e0c8.d->d58);
    func_0201dcf4(data_ov004_0213e0c8.d->d5c);
    i = 0;
    goto c1;
b1:
    {
        s32 off = i * 0x18;
        E *e0 = ((D0 *)data_ov004_0213e0c8.d)->ents;
        s32 h = ((E *)((u8 *)e0 + off))->a;
        if (h != 0) func_0201dcf4(h);
    }
    i++;
c1:
    if (i < 32) goto b1;
    func_020e7e38(1);
    r = func_ov004_0213c99c(a, 0xabe5, 0x40);
    func_ov004_021339a4(0);
    data_ov004_0213e0c8.d->f9a0 = 0;
    func_0201dd54(data_ov004_0213e0c8.d->d58);
    func_0201dd54(data_ov004_0213e0c8.d->d5c);
    func_020e7e38(0);
    if (r != 0) {
        if (data_ov004_0213e0c8.d->d84 != 0) {
            func_02027e44(data_ov004_0213e0c8.d->d84);
            data_ov004_0213e0c8.d->d84 = 0;
        }
        a->cb(2);
        i = 0;
        goto c2;
b2:
        {
            s32 off = i * 0x18;
            D0 *d = (D0 *)((u8 *)data_ov004_0213e0c8.d + off);
            if (d->ents[0].a != 0) {
                d->ents[0].b = 1;
                func_0201dd54(((D0 *)((u8 *)data_ov004_0213e0c8.d + off))->ents[0].a);
            }
        }
        i++;
c2:
        if (i < 32) goto b2;
        func_ov004_0213a468(a);
    } else {
        i = 0;
        goto c3;
b3:
        {
            s32 off = i * 0x18;
        E *e0 = ((D0 *)data_ov004_0213e0c8.d)->ents;
        s32 h = ((E *)((u8 *)e0 + off))->a;
            if (h != 0) func_0201dd54(h);
        }
        i++;
c3:
        if (i < 32) goto b3;
    }
    *(s32 *)((u8 *)data_ov004_0213e0c8.d + 0x9f0) = r;
    func_ov004_0213d1d0();
    return r;
}
