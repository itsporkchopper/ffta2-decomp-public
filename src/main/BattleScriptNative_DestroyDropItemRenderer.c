#include "types.h"
extern void DropItemRenderer_Destroy(void *);
typedef struct { u8 pad[0x128]; u8 f128[1]; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_DestroyDropItemRenderer(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    DropItemRenderer_Destroy(vmView->f2d0->f128);
    return 2;
}
