#include "types.h"
typedef struct { u8 pad[0x1c]; u32 f1c; } Q;
typedef struct { u8 pad[8]; Q *f8; } W;
typedef struct { u8 pad[0x208]; u32 f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 BattleScriptNative_GetActionAbilityId(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = vmView->f2d0->f8->f1c;
    return 2;
}
