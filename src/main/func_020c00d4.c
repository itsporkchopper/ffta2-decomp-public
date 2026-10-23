#include "types.h"

typedef struct { u32 a, b, c, d; } V4;
extern V4 data_0213110c;

void func_020c00d4(V4 *p)
{
    if (p) {
        *p = data_0213110c;
    }
}
