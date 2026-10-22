#include "types.h"

extern void func_ov000_01fff130(void *out, void *in, s32 s);
extern s32 func_ov000_01ffeff4(void *in, s32 s);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffe028(void *a, void *b, s32 c);
extern void func_ov000_01ffe66c(void *a, void *b, void *c);
extern void func_ov000_01ffe7a4(void *a, void *b, void *c);
extern void func_ov000_01ffe4d8(void *a);
extern s32 func_ov000_01ffe3bc(s32 a);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(void *a, void *b);
extern void func_ov000_01ffe444(void *a, s32 b);
extern void func_020021a8(void *a, void *b, void *c);
extern void func_02002018(void *a, void *b, s32 c, s32 d, s32 e);
extern void func_0202c0e8(void *o);

typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;

extern s32 func_ov000_01ffe35c(s32 a);

typedef struct {
    u8 pad0[0x251]; u8 f251;
    u8 pad1[0x264 - 0x252];
    u8 f264_a : 2; u8 f264_b : 2; u8 f264_c : 2; u8 f264_d : 2;
    u8 f265_a : 5; u8 f265_f : 1; u8 f265_d : 2;
} Q;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 f1f2_f : 1; } G;
extern G *data_021289dc;

typedef struct {
    M64 b4;
    M64 b44;
    V16 v84;
    V16 v94;
    V16 va4;
    s32 vb4[4];
    V16 vc4;
    V16 vd4;
} W;

void func_0202ca30(u8 *o, s32 a)
{
    W w;
    Q *q;
    s32 r5;
    s32 s;
    q = *(Q **)(o + 0xec);
    s = a >> 12;
    func_ov000_01fff130(&w.vc4, (u8 *)q + 0xa4, s);
    func_ov000_01fff130(&w.v94, (u8 *)q + 0x27c, s);
    func_ov000_01fff130(&w.vd4, (u8 *)q + 0x2b0, s);
    if (data_021289dc->f1f2_f) {
        func_ov000_01ffe94c(&w.vc4, (u8 *)data_021289dc + 0x1a4);
    }
    func_ov000_01fff130(&w.va4, (u8 *)q + 0x2e4, s);
    r5 = func_ov000_01ffeff4((u8 *)q + 0x60, s);
    func_ov000_01ffe028(&w.vd4, &w.b44, q->f251);
    func_02002018(&w.b44, &w.b44, w.va4.w[0], w.va4.w[1], w.va4.w[2]);
    if (q->f264_d != 1 && q->f264_d != 2 && q->f264_d == 3) {
        func_ov000_01ffe66c(&w.b4, o + 0x11c, o + 0x12c);
        func_020021a8(&w.b44, &w.b4, &w.b44);
    }
    func_ov000_01ffd224(&w.b44);
    switch (q->f264_c) {
    case 0:
        w.vb4[0] = func_ov000_01ffe3bc(w.v94.w[0]) - (s32)w.v94.w[0] / 2;
        w.vb4[1] = func_ov000_01ffe3bc(w.v94.w[1]);
        w.vb4[2] = func_ov000_01ffe3bc(w.v94.w[2]) - (s32)w.v94.w[2] / 2;
        break;
    case 1:
        switch (func_ov000_01ffe35c(6)) {
        case 0:
            w.vb4[0] = func_ov000_01ffe3bc(w.v94.w[0]);
            w.vb4[1] = func_ov000_01ffe3bc(w.v94.w[1]);
            w.vb4[2] = w.v94.w[2];
            break;
        case 1:
            w.vb4[0] = w.v94.w[0];
            w.vb4[1] = func_ov000_01ffe3bc(w.v94.w[1]);
            w.vb4[2] = func_ov000_01ffe3bc(w.v94.w[2]);
            break;
        case 2:
            w.vb4[0] = func_ov000_01ffe3bc(w.v94.w[0]);
            w.vb4[1] = w.v94.w[1];
            w.vb4[2] = func_ov000_01ffe3bc(w.v94.w[2]);
            break;
        case 3:
            w.vb4[0] = func_ov000_01ffe3bc(w.v94.w[0]);
            w.vb4[1] = func_ov000_01ffe3bc(w.v94.w[1]);
            w.vb4[2] = 0;
            break;
        case 4:
            w.vb4[0] = 0;
            w.vb4[1] = func_ov000_01ffe3bc(w.v94.w[1]);
            w.vb4[2] = func_ov000_01ffe3bc(w.v94.w[2]);
            break;
        case 5:
            w.vb4[0] = func_ov000_01ffe3bc(w.v94.w[0]);
            w.vb4[1] = 0;
            w.vb4[2] = func_ov000_01ffe3bc(w.v94.w[2]);
            break;
        }
        w.vb4[0] = w.vb4[0] - (s32)w.v94.w[0] / 2;
        w.vb4[2] = w.vb4[2] - (s32)w.v94.w[2] / 2;
        break;
    case 2: {
        s32 m;
        w.vb4[0] = 0;
        w.vb4[1] = 0;
        w.vb4[2] = 0;
        m = func_ov000_01ffe35c(8);
        if (m & 1) w.vb4[0] = w.v94.w[0];
        if (m & 2) w.vb4[1] = w.v94.w[1];
        if (m & 4) w.vb4[2] = w.v94.w[2];
        w.vb4[0] = w.vb4[0] - (s32)w.v94.w[0] / 2;
        w.vb4[2] = w.vb4[2] - (s32)w.v94.w[2] / 2;
        break;
    }
    case 3:
        break;
    }
    switch (q->f265_d) {
    case 0:
        w.vb4[1] = w.vb4[1] - (s32)w.v94.w[1] / 2;
        break;
    case 1:
        w.vb4[1] = w.vb4[1] - w.v94.w[1];
        break;
    case 2:
        break;
    }
    func_ov000_01ffd29c(w.vb4, o + 0x6c);
    func_ov000_01fff130(&w.v84, (u8 *)q + 0x70, s);
    func_ov000_01ffe94c(o + 0x6c, &w.v84);
    switch (q->f264_b) {
    case 0:
        func_ov000_01ffe028(&w.vc4, &w.b44, q->f251);
        break;
    case 1:
        func_ov000_01ffe028(&w.vc4, &w.b4, q->f251);
        func_020021a8(&w.b4, &w.b44, &w.b44);
        break;
    case 2:
        func_ov000_01ffe4d8(o + 0x11c);
        func_ov000_01ffe7a4(&w.b4, o + 0x11c, o + 0x12c);
        func_ov000_01ffe028(&w.vc4, &w.b44, (*(Q **)(o + 0xec))->f251);
        func_020021a8(&w.b44, &w.b4, &w.b44);
        break;
    }
    *(M64 *)(o + 0x2c) = w.b44;
    func_0202c0e8(o);
    func_ov000_01ffd224(o + 0x2c);
    if (q->f265_f) {
        w.vb4[0] = 0x1000;
        w.vb4[1] = 0;
        w.vb4[2] = 0;
        func_ov000_01ffd29c(w.vb4, o + 0x7c);
        func_ov000_01ffe4d8(o + 0x7c);
        func_ov000_01ffe444(o + 0x7c, r5);
    } else {
        w.vb4[0] = r5;
        w.vb4[1] = 0;
        w.vb4[2] = 0;
        func_ov000_01ffd29c(w.vb4, o + 0x7c);
    }
}
