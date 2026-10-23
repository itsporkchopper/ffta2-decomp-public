#include "types.h"
typedef struct { u8 pad[0x108]; void *list; } S;
extern void *func_020415ec(void *l);
void func_02103df8(S *s)
{
    s->list = func_020415ec(s->list);
}
