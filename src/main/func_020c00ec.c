#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
extern V4 data_0213110c;
extern void func_02009594(void *p, s32 v, s32 n);
void func_020c00ec(V4 *p)
{
    if (p == 0) { func_02009594(&data_0213110c, 0, 16); return; }
    data_0213110c = *p;
}
