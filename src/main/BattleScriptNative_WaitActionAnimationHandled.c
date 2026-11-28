#include "types.h"
typedef struct V { u8 pad[0xc]; void (*f)(s32); } V;
typedef struct T { V *v; u8 pad[0xa]; u8 b0 : 6; u8 fl : 1; u8 b7 : 1; } T;
s32 BattleScriptNative_WaitActionAnimationHandled(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    T *t = *(T **)(vmView + 0x2d0);
    goto c;
b:
    t->v->f(1);
c:
    if (t->fl == 0) goto b;
    return 2;
}
