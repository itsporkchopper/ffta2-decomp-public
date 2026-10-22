#include "types.h"

typedef struct { u8 pad[0x7c]; u8 *f7c; } W;
typedef struct { u8 pad[0x9c]; W *f9c; } A;
typedef struct { u8 pad[0x1e4]; A *a; u32 pad2; void *b; void *c; void *d; } O;
typedef struct { u8 b; u8 pad[15]; } E;

extern E data_ov012_02137494[];
extern void func_ov012_0213467c(A *, u32);
extern void func_020b1834(void *);
extern void func_ov012_02134fd0(void *, u32);
extern void func_ov012_021362d0(O *, u8);
extern void func_020a2ae8(u32);

static inline u8 lim(u8 i)
{
    if (i < 3) return data_ov012_02137494[i].b;
    return 0;
}

void func_ov012_0213633c(O *o, u32 v)
{
    u8 *p;
    u8 m;
    if (*((u8 *)o + 0x86) == v) return;
    func_020a2ae8(9);
    if (o->a != 0) {
        func_ov012_0213467c(o->a, v);
        if (o->a->f9c != 0 && (p = o->a->f9c->f7c) != 0) {
            func_020b1834(p + 0x24);
        }
    }
    if (o->b != 0) {
        func_ov012_02134fd0(o->b, v);
    }
    m = lim(v);
    *((u8 *)o + 0x86) = v;
    if (*((u8 *)o + 0x87) >= m) {
        func_ov012_021362d0(o, 0);
    }
}
