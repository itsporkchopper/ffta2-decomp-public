#include "types.h"

typedef struct N {
    u32 f0;
    u32 f4;
    struct N *f8;
} N;

void PMi_DeleteList(N **h, N *n)
{
    N *cur;
    N *prev;
    if (h == 0 || (prev = cur = *h) == 0) {
        return;
    }
    do {
        if (cur == n) {
            if (cur == prev) {
                *h = cur->f8;
            } else {
                prev->f8 = cur->f8;
            }
            return;
        }
        prev = cur;
        cur = cur->f8;
    } while (cur != 0);
}
