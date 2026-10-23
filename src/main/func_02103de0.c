#include "types.h"
typedef struct { u8 pad[0x108]; void *list; } S;
extern void *func_020415d8(void *l);
void func_02103de0(S *s)
{
    s->list = func_020415d8(s->list);
}
