#include "types.h"
typedef struct { u16 a; u8 p[0x12]; u16 b; } S;
extern S *func_020cb14c(void);
BOOL func_02047150(void)
{
    S *s = func_020cb14c();
    if (s->b == 0x11) return 1;
    return s->a == 0;
}
