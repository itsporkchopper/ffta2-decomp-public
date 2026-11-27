#include "types.h"

typedef struct T { s32 v[11]; } T;
extern const T data_02119940;

s32 Efx_GetTextureDimensionExponent(s32 x)
{
    T t = data_02119940;
    s32 i = 0;
    goto c;
b:
    if (x <= t.v[i]) return i;
    i++;
c:
    if (i <= 10) goto b;
    return i;
}
