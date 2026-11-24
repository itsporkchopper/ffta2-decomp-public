#include "types.h"

typedef struct {
    u64 s;
    u64 m;
    u64 a;
} R;
extern R gRngState;

void func_0201eb38(void)
{
    R *r = &gRngState;
    r->s = *(u32 *)0x027ffc3c;
    r->m = 0x5d588b656c078965ULL;
    r->a = 0x269ec3;
}
