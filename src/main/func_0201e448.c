#include "types.h"

typedef struct Th { u8 pad[0x64]; u32 f64; } Th;
extern Th **data_0211e9ac;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32 s);
extern void func_020073dc(Th *t, u32 a);

void func_0201e448(Th *a, Th *b)
{
    u32 s = func_02008b2c();
    Th *p;
    a->f64 = 1;
    b->f64 = 1;
    p = *data_0211e9ac;
    p->f64 = 0;
    func_020073dc(p, 0);
    func_02008b40(s);
}
