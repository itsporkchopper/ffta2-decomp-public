#include "types.h"
extern void func_02002d30(void *a, s32 b, void *out);
extern s32 func_02002d64(void *a, void *b);
typedef struct { s32 x, y, z; } V;
BOOL func_02059d78(void *a, void *b, s32 n)
{
    V v1, v2;
    func_02002d30(a, n, &v1);
    func_02002d30(b, n, &v2);
    v1.y = 0;
    v2.y = 0;
    return func_02002d64(&v1, &v2) <= 0;
}
