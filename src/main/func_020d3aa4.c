#include "types.h"
typedef struct { u8 p[7]; s8 n; s16 q[6]; } Q;
extern Q *func_020d3a48(void);
void func_020d3aa4(void)
{
    Q *q = func_020d3a48();
    s32 i = 0;
    goto c;
b:
    q->q[i] = q->q[i + 1];
    i++;
c:
    if (i < q->n - 1) goto b;
    q->n = q->n - 1;
    q->q[q->n] = 0;
}
