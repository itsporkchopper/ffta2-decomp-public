#include "types.h"

typedef struct N {
    void (*f0)(u32);
    u32 f4;
    struct N *f8;
} N;

void PMi_ExecuteList(N *n)
{
    if (n == 0) {
        return;
    }
    do {
        n->f0(n->f4);
        n = n->f8;
    } while (n != 0);
}
