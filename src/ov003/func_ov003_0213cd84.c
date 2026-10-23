#include "types.h"
typedef struct { s16 a; s16 b; s32 pad; } E;
typedef struct { s32 off; s32 n; } H;
typedef struct { u8 pad[0x7de8]; E *edges; s32 n; s32 res; s32 pad2; u8 idx; } St;
extern St *data_ov003_0213f0a0;
extern u32 func_ov003_0213c4d0(s32 x);
extern u32 func_ov003_0213c4e0(s32 x);
extern BOOL func_ov003_0213c418(s32 a, s32 b);
extern void func_ov003_02132fc0(s32 x);
extern void func_ov003_0213ca88(void);
extern void func_0201de00(void *fn, void *p, s32 sz, s32 a, s32 b, s32 m, s32 off);

s32 func_ov003_0213cd84(H *h, s32 a, s32 b, s32 mode, s32 off) {
    s32 o;
    E *e = (E *)((u8 *)h + 8 + h->off * 4);
    s32 i = 0;
    if (mode == 0) {
        goto c0;
    b0:
        if (func_ov003_0213c4d0(e[i].a) != 0 && func_ov003_0213c4d0(e[i].b) != 0) {
            if (a == e[i].a && b == e[i].b) {
                if (func_ov003_0213c418(a, b) != 0) goto done;
            }
            if (b == e[i].a && a == e[i].b) {
                if (func_ov003_0213c418(a, b) != 0) goto done;
            }
        }
        i++;
    c0:
        if (i < h->n) goto b0;
        o = 0;
        goto done;
    } else {
        o = off;
        goto c1;
    b1:
        if (func_ov003_0213c4e0(o + e[i].a) != 0 && func_ov003_0213c4e0(o + e[i].b) != 0) {
            if (a == e[i].a && b == e[i].b) goto done;
            if (b == e[i].a && a == e[i].b) goto done;
        }
        i++;
    c1:
        if (i < h->n) goto b1;
    }
done:
    if (i == h->n) {
        data_ov003_0213f0a0->res = 0xffff;
        data_ov003_0213f0a0->edges = e;
        data_ov003_0213f0a0->n = h->n;
        func_0201de00(func_ov003_0213ca88, (u8 *)data_ov003_0213f0a0 + 0xde0, 0x2000, a, b, mode, *(volatile s32 *)&off);
    } else {
        data_ov003_0213f0a0->res = 1;
        data_ov003_0213f0a0->idx = i;
    }
    if (data_ov003_0213f0a0->res != 0xffff) return 1;
    func_ov003_02132fc0(0xa);
    return 0;
}
