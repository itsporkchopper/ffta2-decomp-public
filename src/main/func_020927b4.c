#include "types.h"
typedef struct N { struct N *next; } N;
extern N *data_0212ef14;
BOOL func_020927b4(N *n)
{
    N *p;
    if (n == 0) {
        switch ((s32)data_0212ef14) {
        default: return 1;
        case 0: return 0;
        }
    }
    p = data_0212ef14;
    goto cond;
body:
    if (p == n) return 1;
    p = p->next;
cond:
    if (p != 0) goto body;
    return 0;
}
