#include "types.h"
extern void Efx_RequestHandleRelease(s32);
typedef struct { u8 pad[0x110]; s32 f110; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_RequestCurrentEffectRelease(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    Efx_RequestHandleRelease(vmView->f2d0->f110);
    return 2;
}
