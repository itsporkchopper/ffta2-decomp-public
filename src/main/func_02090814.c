#include "types.h"
typedef struct { u8 p[0xc]; u32 f : 1; } H;
extern H *func_0208c3f0();
BOOL func_02090814(s32 a)
{
    H *h = func_0208c3f0(a);
    if (h == 0) return 0;
    h->f = 0;
    return 1;
}
