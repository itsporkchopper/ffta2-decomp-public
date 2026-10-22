#include "types.h"

typedef struct {
    u32 a, b, c;
} T;
extern T data_021260d8[];

void func_0201f578(u32 n, u32 v)
{
    T *t = &data_021260d8[n];
    t->c = v;
}
