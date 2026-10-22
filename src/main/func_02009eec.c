#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
extern struct { N *f0; u32 f4; N *f8; N *fc; N *f10; s32 f14; u32 f18; u32 f1c; u32 f20; } data_0211ed80;
extern N *data_0211eda4[];
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02008b9c(u32);
extern u32 func_0200a618(void);
N *func_02009eec(u32 flag) {
    u32 s;
    N *n;
    N *t;
    s32 idx;
    s32 nx;
    N **tb;
    s = func_02008b2c();
    if (flag & 1) {
        if (data_0211ed80.f4 == func_0200a618()) {
            do {
                func_02008b40(s);
                func_02008b9c(100);
                s = func_02008b2c();
            } while (data_0211ed80.f4 == func_0200a618());
        }
    } else {
        if (data_0211ed80.f4 == func_0200a618()) {
            func_02008b40(s);
            return 0;
        }
    }
    tb = data_0211eda4;
    idx = data_0211ed80.f14;
    nx = idx + 1;
    n = tb[idx];
    data_0211ed80.f14 = nx;
    if (nx > 8) data_0211ed80.f14 = 0;
    t = n;
    if (n->next != 0) {
        do {
            t = t->next;
        } while (t->next != 0);
    }
    if (data_0211ed80.f10 != 0) data_0211ed80.f10->next = n;
    else data_0211ed80.f0 = n;
    data_0211ed80.f10 = t;
    data_0211ed80.f1c = data_0211ed80.f1c - 1;
    data_0211ed80.f4 = data_0211ed80.f4 + 1;
    func_02008b40(s);
    return n;
}
