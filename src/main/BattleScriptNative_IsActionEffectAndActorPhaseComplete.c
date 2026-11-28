#include "types.h"
typedef struct { u8 pad[0xe]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; } W;
typedef struct { u8 pad[0x208]; u32 f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 BattleScriptNative_IsActionEffectAndActorPhaseComplete(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = vmView->f2d0->b5;
    return 2;
}
