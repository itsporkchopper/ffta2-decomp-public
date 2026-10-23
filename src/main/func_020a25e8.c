#include "types.h"
typedef struct { u32 pad[2]; u32 f8, fc; } N;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
extern struct { N *a; N *b; } data_0212f048;
extern u8 data_0212f054[];
extern N *func_0208645c(N *, u32);
extern R *func_020861a0(void *, u32, u32);
extern void func_02085864(R *, void *);
extern void func_020858ac(N *, void *);
extern void func_020861ac(void *, N *);
extern void func_02087ce0(u32);
u32 func_020a25e8(u32 n) {
    R *r;
    N *g = data_0212f048.b;
    N *e = func_0208645c(g, n);
    if (e != 0) {
        r = func_020861a0(data_0212f054, 6, 0x14);
        r->f8 = e->f8;
        r->fc = n;
        func_02085864(r, &g->fc);
        e->f8 = e->f8 + r->fc;
        e->fc = e->fc - r->fc;
        if (e->fc == 0) {
            func_020858ac(e, &g->f8);
            func_020861ac(data_0212f054, e);
        }
        func_02087ce0(r->f8);
        return r->f8;
    }
    return -1;
}
