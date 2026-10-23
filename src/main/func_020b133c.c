#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 lo : 19;
    u32 t : 3;
} El;

typedef struct {
    u32 f0;
    El **arr;
    u32 n;
} O;

extern void func_020aff20(El *e);
extern void func_0201f188(void *p);

void func_020b133c(O *o)
{
    El **p;
    u32 i;

    if (o == 0 || (p = o->arr) == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    switch (p[0]->t) {
    case 3:
        func_020aff20(p[0]);
        break;
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    }
    i++;
    p++;
cond:
    if (i < o->n) goto body;
    func_0201f188(o->arr);
    o->arr = 0;
}
