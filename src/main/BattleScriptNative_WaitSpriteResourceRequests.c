#include "types.h"
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *v; } V;
typedef struct { u8 pad[0x2d0]; V *f2d0; } S;
extern u8 *Battle_GetContext(void);
s32 BattleScriptNative_WaitSpriteResourceRequests(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    V *q = vmView->f2d0;
    for (;;) {
        if (*(s32 *)(Battle_GetContext() + 0x3dd0) == 0) break;
        q->v->f(1);
    }
    return 2;
}
