#include "types.h"
typedef struct { u8 p[7]; s8 n; s16 q[6]; } Q;
extern Q *func_020d3a48(void);
extern void func_02009594(void *, s32, s32);
void func_020d3b0c(void)
{
    Q *q = func_020d3a48();
    q->n = 0;
    func_02009594(q->q, 0, 0xc);
}
