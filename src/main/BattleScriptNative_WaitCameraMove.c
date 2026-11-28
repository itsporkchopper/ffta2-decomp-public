#include "types.h"
extern s32 Battle_GetCameraMoveState(void);
typedef struct { void (*f[4])(s32); } V;
typedef struct { V *v; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_WaitCameraMove(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    W *w = vmView->f2d0;
    for (;;) {
        if (Battle_GetCameraMoveState() == 0) break;
        w->v->f[3](1);
    }
    return 2;
}
