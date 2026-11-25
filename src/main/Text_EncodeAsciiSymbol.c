#include "types.h"
typedef struct { s8 a; u8 b; } P;
typedef struct { P p[10]; } T;
extern const T data_02119c44;
u8 Text_EncodeAsciiSymbol(s32 v)
{
    s32 i = 0;
    T t = data_02119c44;
    goto cond;
body:
    if (v == t.p[i].a) return t.p[i].b + 1;
    i++;
cond:
    if (t.p[i].a != 0) goto body;
    return 0x74;
}
