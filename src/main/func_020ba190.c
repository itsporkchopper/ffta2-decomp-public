#include "types.h"

typedef struct {
    void *f0;
    u8 f4;
} A;

extern void *Unit_GetProperty(void *u, u32 n);
extern void *func_020ba154(A *a, void *s, u32 n);
extern void *func_020ba1f4(u8 *idx);

void *func_020ba190(A *a)
{
    void *p;
    u8 n;

    if (a == 0) return 0;
    p = Unit_GetProperty(a, 1);
    if (p != 0) {
        return func_020ba154(a, p, (u8)(a->f4 - 1));
    }
    p = func_020ba1f4(&n);
    return func_020ba154(a, p, n);
}
