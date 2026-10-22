#include "types.h"

typedef struct N { u8 pad[0x14]; struct N *n14; struct N *n18; } N;
typedef struct F { u8 pad[0x264]; u8 f : 2; } F;
extern void func_02031964(N *n, u8 *o);

void func_0202ecf8(u8 *o)
{
    N *n = *(N **)(o + 0xf8);
    N *nx;
    if (n == 0) return;
    if ((*(F **)(o + 0xec))->f == 0) {
        goto c1;
    b1:
        nx = n->n18;
        func_02031964(n, o);
        n = nx;
    c1:
        if (n != 0) goto b1;
        return;
    }
    n = *(N **)(o + 0x100);
    goto c2;
b2:
    nx = n->n14;
    func_02031964(n, o);
    n = nx;
c2:
    if (n != 0) goto b2;
}
