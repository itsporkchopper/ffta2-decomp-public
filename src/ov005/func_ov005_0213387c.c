#include "types.h"

typedef struct { u16 h[8]; } T16;
typedef struct { s32 a, b, c, d; } R16;
typedef struct {
    u8 pad[0x24]; u8 sub24[0x58]; u8 *f7c; u8 sub80[0x50]; R16 r0; u32 padx; R16 r1;
} Obj;
typedef struct { u8 pad[4]; s16 s4; s16 s6; u16 h8; u16 ha; } P;

extern u8 *data_ov005_02138dc0;
extern T16 data_ov005_02138cd6;

extern void func_020b18dc(void *, u32);
extern P *func_020b1084(void *, u32, u32, void *);
extern u32 *func_020b1888(void *, u32);
extern void func_020b3790(void *, void *);
extern void func_020b37c4(void *, s32, u32, u32);
extern void func_020b278c(void *, s32, s32, u32, u32);
extern void func_020b020c(void *, u32, u32);
extern void func_020b3be0(void *, u32, u32, u32);
extern void func_020b2574(void *, void *);
extern void func_020b4c24(void *, void *, u32, u32);
extern void func_020b25c8(void *);
extern void func_020e0efc(u32, u32, u32);
extern void func_020e0ac0(u32, u32, u32, u32);
extern void func_020ca9bc(void *);
extern void func_020e0b90(u32);
extern void func_020caa18(void *);
extern u32 func_0201ead8(void);
extern u32 func_0201eae8(void);
extern u32 func_0201eac8(void);
extern u32 func_020ca450(void);
extern void func_020b472c(void *, u32, u32, u32, u32);
extern s32 Stub_ReturnZero(void *, u32);
extern s32 func_ov005_02133614(void);

s32 func_ov005_0213387c(Obj *o, s32 *msg)
{
    s32 ra[4];
    T16 t;
    if (msg[0] <= 5) {
        if (msg[0] < 1) goto L_def;
        if (msg[0] == 1) goto L_1;
        if (msg[0] == 4) goto L_4;
        if (msg[0] != 5) goto L_def;
        goto L_5;
    } else {
        if (msg[0] > 13) goto L_def;
        if (msg[0] < 12) goto L_def;
        if (msg[0] == 12) goto L_c;
        if (msg[0] != 13) goto L_def;
        goto L_d;
    }
    {
    L_1: {
        P *p;
        if (o != 0) {
            func_020b18dc(&o->pad[0x24], 0x28);
        }
        {
            u32 x = *(u32 *)(data_ov005_02138dc0 + 0x38);
            if (o != 0) {
                p = func_020b1084(&o->pad[0x24], x, 0, o);
            } else {
                p = 0;
            }
        }
        o->f7c = (u8 *)func_020b1888(&o->pad[0x24], 0x18)[5];
        func_020b3790(o->f7c, func_ov005_02133614);
        func_020b37c4(o->f7c, *(s16 *)(o->f7c + 0x9e), 6, 0);
        func_020b278c(o, p->s4, p->s6, p->h8, p->ha);
        func_020b020c(func_020b1888(&o->pad[0x24], 0x19), 0x3e89, 0);
        func_020b3be0(o->f7c, 0, 4, 1);
        t = data_ov005_02138cd6;
        func_020b2574(o, &t);
        func_020b4c24(o->f7c, o->sub80, 0xffff, 0);
        *(R16 *)ra = o->r0;
        ra[1] += 0x10;
        ra[3] += 0x10;
        o->r0 = *(R16 *)ra;
        *(R16 *)ra = o->r1;
        ra[1] += 0x10;
        ra[3] += 0x10;
        o->r1 = *(R16 *)ra;
        if (o->f7c != 0) {
            *(u8 *)(o->f7c + 0xbf) = 1;
        }
        func_020b25c8(o);
        func_020e0efc(2, 0, 0x9d);
        func_020e0ac0(1, 1, 0x23de, 0);
        goto L_ret;
    }
    L_5:
        func_020ca9bc(o->sub80);
        goto L_ret;
    L_4:
        func_020e0b90(1);
        func_020caa18(o->sub80);
        goto L_ret;
    L_c: {
        u8 *s = o->f7c;
        u32 a = func_0201ead8();
        u32 b = func_0201eae8();
        u32 c = func_0201eac8();
        func_020b472c(s, a, b, c, func_020ca450());
        goto L_ret;
    }
    L_d:
        switch (msg[1]) {
        case 0x8000:
            break;
        case 0x8001: {
            u8 *s = o->f7c;
            s32 idx;
            if (s == 0) {
                idx = 0;
            } else {
                idx = *(s16 *)(s + 0x9e) * (*(s16 *)(s + 0xa6) + *(s16 *)(s + 0xa4))
                      + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
            }
            switch (idx) {
            case 0: case 1: case 2: case 3:
                *(s8 *)(data_ov005_02138dc0 + 0x3ef) = idx;
                break;
            case 4:
                *(s8 *)(data_ov005_02138dc0 + 0x3ef) = 4;
                break;
            case 5:
                *(s8 *)(data_ov005_02138dc0 + 0x3ef) = 5;
                break;
            }
            break;
        }
        case 0x8002:
            func_020b3be0(o->f7c, 0, 4, 1);
            break;
        }
        goto L_ret;
    L_def:
        return Stub_ReturnZero(o, 0);
    }
L_ret:
    return 0;
}
