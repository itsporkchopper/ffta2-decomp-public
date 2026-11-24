#include "types.h"

typedef struct {
    s32 a, b, c;
} V3;

extern s32 UiObj_CallHandler(void *o, V3 *v);

s32 func_020b2844(void *o, s32 b, s32 c)
{
    V3 v;
    v.a = 13;
    v.b = b;
    v.c = c;
    return UiObj_CallHandler(o, &v);
}
