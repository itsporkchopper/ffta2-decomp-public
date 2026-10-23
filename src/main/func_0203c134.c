#include "types.h"
typedef struct { u8 pad[0xc]; void (*fn)(s32); } S;
extern s32 func_0201fa04(void);
void func_0203c134(S *s)
{
    for (;;) {
        if (func_0201fa04() > 0) return;
        s->fn(1);
    }
}
