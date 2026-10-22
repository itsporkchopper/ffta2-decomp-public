#include "types.h"

typedef struct { u32 a[4]; } T;
extern const T data_021197f0;

u32 func_02022f10(s32 n)
{
    T t = data_021197f0;
    return t.a[n - 1];
}
