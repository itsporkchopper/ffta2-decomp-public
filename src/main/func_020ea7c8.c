#include "types.h"

typedef struct N {
    struct N *next;
    u8 pad[0xc];
    u8 f10[0x1c];
    u8 f2c;
} N;

typedef struct {
    N *head;
} L;

typedef struct {
    u8 pad[8];
    L *l;
} O;

extern void func_0204d344(void *p);

void func_020ea7c8(O *o)
{
    N *n = o->l->head;
    goto cond;
body:
    if (n->f2c > 1) {
        func_0204d344(n->f10);
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
