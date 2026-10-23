#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } S;
extern s32 func_0201fa04(void);
void func_02048fec(S *s)
{
    for (;;) {
        if (func_0201fa04() > 0) return;
        s->f(1);
    }
}
