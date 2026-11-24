#include "types.h"

typedef struct N {
    struct N *f0;
    u32 f4;
    struct N *f8;
} N;

void PMi_PrependList(N **h, N *n)
{
    if (h != 0) {
        n->f8 = *h;
        *h = n;
    }
}
