#include "types.h"

typedef struct N {
    u32 f0, f4, f8;
    struct N *next;
} N;

void FrmHeap_FreeTail(u32 *h)
{
    N *n = (N *)h[11];
    while (n != 0) {
        n->f8 = h[7];
        n = n->next;
    }
    h[10] = h[7];
}
