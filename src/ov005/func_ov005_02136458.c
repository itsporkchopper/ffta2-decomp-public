#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct S { u8 pad[0x34]; void *p; } S;
extern S *data_ov005_02138dc0;
extern void func_0204a944(s32);
extern s32 func_0205355c(void *);

void func_ov005_02136458(C *c, s32 a)
{
    func_0204a944(1);
    for (;;) {
        if (a == func_0205355c(data_ov005_02138dc0->p)) return;
        c->cb(1);
    }
}
