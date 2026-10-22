#include "types.h"

extern void func_ov000_01fff130(void *out, void *in, s32 s);
extern s32 func_ov000_01ffeff4(void *in, s32 s);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffe028(void *a, void *b, s32 c);
extern void func_ov000_01ffe7a4(void *a, void *b, void *c);
extern void func_ov000_01ffe4d8(void *a);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(void *a, void *b);
extern void func_ov000_01ffe444(void *a, s32 b);
extern void func_020021a8(void *a, void *b, void *c);
extern void func_0202c0e8(void *o);

typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;

typedef struct {
    u8 pad0[0x251]; u8 f251;
    u8 pad1[0x264 - 0x252];
    u8 f264_a : 2; u8 f264_b : 2; u8 f264_c : 2; u8 f264_d : 2;
    u8 f265_a : 5; u8 f265_f : 1;
} Q;

typedef struct {
    u8 pad0[0x2c]; M64 m2c;
    u8 pad1[0x6c - 0x6c]; 
} Dummy;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 f1f2_f : 1; } G;
extern G *data_021289dc;

typedef struct {
    V16 a0;
    M64 b10;
    M64 b50;
    s32 v90[4];
    V16 va0;
} W;

void func_0202c22c(u8 *o, s32 a)
{
    W w;
    Q *q = *(Q **)(o + 0xec);
    s32 s = a >> 12;
    s32 r5;
    func_ov000_01fff130(&w.a0, (u8 *)q + 0x70, s);
    *(V16 *)(o + 0x6c) = w.a0;
    r5 = func_ov000_01ffeff4((u8 *)q + 0x60, s);
    func_ov000_01fff130(&w.va0, (u8 *)q + 0xa4, s);
    if (data_021289dc->f1f2_f) {
        func_ov000_01ffe94c(&w.va0, (u8 *)data_021289dc + 0x1a4);
    }
    func_ov000_01ffe028(&w.va0, &w.b50, q->f251);
    if (q->f264_d != 1 && q->f264_d != 2 && q->f264_d == 3) {
        func_ov000_01ffe7a4(&w.b10, o + 0x11c, o + 0x12c);
        func_020021a8(&w.b50, &w.b10, &w.b50);
    }
    if (q->f264_b != 0 && q->f264_b != 1 && q->f264_b == 2) {
        func_ov000_01ffe4d8(o + 0x11c);
        func_ov000_01ffe7a4(&w.b10, o + 0x11c, o + 0x12c);
        func_ov000_01ffe028(&w.va0, &w.b50, (*(Q **)(o + 0xec))->f251);
        func_020021a8(&w.b50, &w.b10, &w.b50);
    }
    *(M64 *)(o + 0x2c) = w.b50;
    func_0202c0e8(o);
    func_ov000_01ffd224(o + 0x2c);
    if (q->f265_f) {
        w.v90[0] = 0x1000;
        w.v90[1] = 0;
        w.v90[2] = 0;
        func_ov000_01ffd29c(w.v90, o + 0x7c);
        func_ov000_01ffe4d8(o + 0x7c);
        func_ov000_01ffe444(o + 0x7c, r5);
    } else {
        w.v90[0] = r5;
        w.v90[1] = 0;
        w.v90[2] = 0;
        func_ov000_01ffd29c(w.v90, o + 0x7c);
    }
}
