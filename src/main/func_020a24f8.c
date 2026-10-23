#include "types.h"
typedef struct { u32 pad[2]; u32 f8, fc; } N;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
extern struct { N *a; N *b; } data_0212f048;
extern u8 data_0212f054[];
extern N *func_02086304(N *, u32);
extern R *func_020861a0(void *, u32, u32);
extern void func_0208632c(R *, void *, void *);
extern void func_020858ac(N *, void *);
extern void func_020861ac(void *, N *);
u32 func_020a24f8(N *p) {
    N *g = data_0212f048.a;
    N *e = func_02086304(p, g->fc);
    R *r;
    if (e == 0) {
        return 0;
    }
    r = func_020861a0(data_0212f054, 6, 0x14);
    r->f8 = e->f8;
    r->fc = e->fc;
    func_0208632c(r, &g->f8, data_0212f054);
    func_020858ac(e, &g->fc);
    func_020861ac(data_0212f054, e);
    return 1;
}
