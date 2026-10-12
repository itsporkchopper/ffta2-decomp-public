#include "types.h"

typedef struct { s8 v; u8 b; s8 c; s8 d; s16 e; s16 f; } E;
extern E *func_ov004_021343a8(void);

void func_ov004_021343f4(s16 a, s16 b, u8 c)
{
    E *e = func_ov004_021343a8();
    e->v = 1;
    e->e = a;
    e->f = b;
    e->c = 0;
    e->d = 0;
    e->b = c;
}
