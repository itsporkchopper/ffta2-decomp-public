#include "types.h"
typedef struct { u32 a; void *b; } R;
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } S;
extern s32 func_02020000(u32 h);
extern void func_0201ffe8(u32 h);
extern void func_0203c9f0(void *p, void *q);
extern void func_0201f188(void *p);
void func_0203ca24(void *p, R *r, S *s)
{
w:  if (func_02020000(r->a) == 0) {
        s->f0c(1);
        goto w;
    }
    func_0201ffe8(r->a);
    func_0203c9f0(p, r->b);
    func_0201f188(r->b);
}
