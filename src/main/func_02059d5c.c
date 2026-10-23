#include "types.h"
extern void func_0205ed58();
typedef struct { u8 p[0xd8]; u16 fd8; } N;
void func_02059d5c(void *a, N *n, s32 f)
{
    n->fd8 = (f != 0);
    func_0205ed58(a, n);
}
