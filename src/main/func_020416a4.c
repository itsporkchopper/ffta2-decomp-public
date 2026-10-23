#include "types.h"

typedef struct N {
    struct N *next;
} N;

s32 func_020416a4(N *n)
{
    s32 c = 0;
    while (n != 0) {
        n = n->next;
        c++;
    }
    return c;
}
