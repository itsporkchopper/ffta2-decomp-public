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

extern void Text_DrawLine(void *p);

void Text_DrawLineListTask(O *o)
{
    N *n = o->l->head;
    goto cond;
body:
    if (n->f2c > 1) {
        Text_DrawLine(n->f10);
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
