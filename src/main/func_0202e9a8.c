#include "types.h"
#pragma opt_propagation off

typedef struct { s32 a, b; } P;
typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;

typedef struct N { u8 pad[0x18]; struct N *next; } N;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u8 pad14[0x1c - 0x14];
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 pad2c[0x104 - 0x2c - 0xc0 + 0xc0 - 0xd8];
} Dummy;

typedef struct {
    u8 pad0[0x10];
    u8 pad10[0x10];
    u8 pad20[0x223 - 0x20];
    u8 k223;
    u8 pad224[0x226 - 0x224];
    u16 f226;
} R2;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u8 pad14[0x1c - 0x14];
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 pad2c[0xec - 0x2c];
    R2 *fec;
    u32 pad_f0;
    u32 ff4;
    N *ff8;
    u8 padfc[0x104 - 0xfc];
    u8 *f104;
    u8 pad108;
    u8 f109;
    u8 pad10a[0x10c - 0x10a];
    V16 f10c;
    P f11c;
    s32 f124;
    u8 pad128[0x12c - 0x128];
    s32 f12c, f130, f134;
} O;

extern void EfxElement_UpdateByKind(N *, void *, s32);
extern V16 Curve_EvaluateVector(void *, s32);
extern u32 EfxNode_GetSourceTransformId(void *);
extern void *EfxTransform_Find(u32, u32);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern void func_ov000_01ffe980(void *, void *);
extern float _fflt(s32);
extern s32 func_ov000_01ffed38(void *, s32);
extern void func_0202ed64(void *, s32, s32);

typedef struct { u8 pad[0x264]; u8 a0 : 2; u8 a2 : 2; u8 a4 : 2; u8 a6 : 2; } Rb;

u32 func_0202e9a8(O *o, s32 t)
{
    N *n;
    N *nx;
    V16 va;
    V16 d;
    s32 z, j, base;
    u32 x;
    u8 k;
    u8 *p;

    if (o->fec == 0) return 0;
    n = o->ff8;
    if (n == 0) goto after;
    goto cond;
body:
    nx = n->next;
    EfxElement_UpdateByKind(n, o, t);
    n = nx;
cond:
    if (n != 0) goto body;
after:
    if (o->f109 != 0) { u32 fl; fl = o->ff8 == 0 ? 0 : (fl = 0, 1); return fl; }
    if (o->f1c != 0 && o->f20 >= (o->f1c << 12)) { u32 fl; fl = o->ff8 == 0 ? 0 : (fl = 0, 1); return fl; }
    o->f20 += t;
    if (o->f20 & 0x80000000) {
        o->f20 = t;
        o->f28 = 0;
    }
    t = o->f20 >> 12;
    o->f24 = t;
    if (((Rb *)o->fec)->a6 == 3 || ((Rb *)o->fec)->a2 == 2) {
        va = Curve_EvaluateVector((u8 *)o->fec + 0x70, o->f24);
        k = o->fec->k223;
        switch (k) {
        case 2:
        case 5:
            x = o->fec->f226;
        chk:
            if (x != 0) {
                void *m = EfxTransform_Find(o->f10, x);
                if (m != 0) {
                    Mtx_SetCurrent(m);
                    Mtx_TransformPoint(&va, &va);
                }
            }
            break;
        case 7:
            x = EfxNode_GetSourceTransformId(o);
            goto chk;
        default:
            break;
        }
        if (o->f24 != 0) {
            *(s64 *)&d = *(s64 *)&va;
            func_ov000_01ffe980(&d, &o->f10c);
            if (0.0f != _fflt(d.x) || 0.0f != _fflt(d.y) || 0.0f != _fflt(d.z)) {
                *(s64 *)&o->f11c = *(s64 *)&d;
                *(s64 *)&o->f10c = *(s64 *)&va;
            }
        } else {
            p = o->f104;
            if (p != 0) {
                *(s64 *)&d = *(s64 *)(p + 0x50);
                func_ov000_01ffe980(&d, o->f104 + 0x60);
                *(s64 *)&o->f11c = *(s64 *)&d;
            } else {
                o->f11c.a = 0;
                o->f11c.b = 0;
            }
            o->f10c = va;
            o->f12c = 0;
            o->f130 = 0x1000;
            o->f134 = 0;
        }
    }
    if (o->f104 != 0) { u32 fl; fl = o->ff8 == 0 ? 0 : (fl = 0, 1); return fl; }
    base = o->f20;
    if (func_ov000_01ffed38((u8 *)o->fec + 0x10, t) > (base - o->f28) >> 12) return 1;
    o->f28 = base;
    base = func_ov000_01ffed38(o->fec, t);
    j = 0;
    z = 0;
    goto c2;
b2:
    func_0202ed64(o, o->f20, z);
    j++;
c2:
    if (j < base) goto b2;
    return 1;
}
