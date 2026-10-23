#include "types.h"
typedef struct { u8 f0; u8 f1; s8 f2; s8 f3; } S;
extern s32 func_02011d18();
BOOL func_02092834(S *s, s32 x, s32 y)
{
    s8 d;
    s8 a;
    if (s->f1 == 5) return 1;
    d = (s8)(y / 16) - (s8)(x / 16);
    if (d < 0) {
        a = func_02011d18(s->f3);
        return func_02011d18(d) <= a;
    } else {
        a = func_02011d18(s->f2);
        return func_02011d18(d) <= a;
    }
}
