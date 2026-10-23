#include "types.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 w[4]; } B16;
typedef struct { s32 m[12]; } M43;
typedef struct {
    u8 pad[0x10];
    V3 a;
    V3 b;
    s32 n;
    s32 m;
} O;
extern const V3 data_02119b8c;
extern const V3 data_02119b98;
extern void func_02043f20(B16 *out, V3 *a, V3 *b, V3 *c);
extern void func_02043c68(O *o, B16 *b, O *o2, s32 n);
extern void func_020439bc(M43 *m, O *o);
extern void func_02001d18(V3 *v, M43 *m, V3 *out);
extern void func_020030c8(s32 k, V3 *a, V3 *b, V3 *r);
extern void func_02002d30(V3 *a, V3 *b, V3 *r);
extern s32 func_02002e24(V3 *v);
BOOL func_02043fe4(O *o, s32 lim) {
    B16 t;
    M43 mat;
    V3 up = data_02119b8c;
    V3 v = data_02119b98;
    V3 d;
    func_02043f20(&t, &o->b, &up, &o->a);
    func_02043c68(o, &t, o, o->n);
    func_020439bc(&mat, o);
    func_02001d18(&v, &mat, &d);
    func_020030c8(o->m, &d, &o->b, &o->b);
    func_02002d30(&o->a, &o->b, &d);
    return func_02002e24(&d) < lim;
}
