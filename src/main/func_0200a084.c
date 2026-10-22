#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
typedef struct { N *f0; u32 f4; N *f8; N *fc; N *f10; u32 f14; u32 f18; u32 f1c; u32 f20; } G;
extern G data_0211ed80;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
void func_0200a084(N *n) {
    u32 s = func_02008b2c();
    G *g = &data_0211ed80;
    N *t = g->fc;
    if (t == 0) {
        g->f8 = n;
    } else {
        t->next = n;
    }
    g->fc = n;
    n->next = 0;
    func_02008b40(s);
}
