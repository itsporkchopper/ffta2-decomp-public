#include "types.h"
extern u32 DropItemRenderer_CreateInstance(void *);
typedef struct { u8 pad[0x128]; u8 f128[1]; } W;
typedef struct { u8 pad[0x208]; u32 f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 BattleScriptNative_CreateDropItemInstance(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = DropItemRenderer_CreateInstance(vmView->f2d0->f128);
    return 2;
}
