#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } N;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
extern struct { N *a; N *b; } data_0212f048;
extern u8 data_0212f054[];
extern void func_02086244(void *, void *);
extern R *func_020861a0(void *, u32, u32);
extern void func_02085864(R *, void *);
void func_020a256c(void) {
    N *g = data_0212f048.a;
    R *r;
    func_02086244(&g->f8, data_0212f054);
    func_02086244(&g->fc, data_0212f054);
    r = func_020861a0(data_0212f054, 6, 0x14);
    r->f8 = g->f0;
    r->fc = g->f4;
    func_02085864(r, &g->f8);
}
