#include "types.h"
typedef struct { u8 pad[0xc]; void (*wait)(s32); } W;
extern BOOL func_02103248(void *o);
void func_0210325c(void *o, W *w)
{
    s32 one = 1;
    for (;;) {
        if (func_02103248(o) != 0) return;
        w->wait(one);
    }
}
