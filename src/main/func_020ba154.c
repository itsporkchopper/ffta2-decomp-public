#include "types.h"

typedef struct {
    void *f0;
    u8 f4;
} A;

extern void *func_020ba108(void *s, A *a);

void *func_020ba154(A *a, void *s, u32 n)
{
    if (s == 0 || n >= 0x12) return 0;
    a->f4 = n + 1;
    a->f0 = s;
    return func_020ba108(s, a);
}
