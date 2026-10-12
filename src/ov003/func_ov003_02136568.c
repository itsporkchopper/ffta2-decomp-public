#include "types.h"

typedef struct S174 { u8 pad[0x7c]; u8 f7c[4]; } S174;
typedef struct G { u8 pad[0x174]; S174 *p174; } G;
extern G *data_ov003_0213f0a0;
extern int func_020ca3f8(u8 *a, u8 *b);
extern int func_020ca7b4(void *p, u32 a, u32 b, u32 c);

BOOL func_ov003_02136568(void)
{
    u8 a, b;
    S174 *p = data_ov003_0213f0a0->p174;
    if (p == 0) return 0;
    if (func_020ca3f8(&a, &b) != 0) {
        if (func_020ca7b4((u8 *)p + 0x7c, a, b, 4) >= 0) return 1;
    }
    return 0;
}
