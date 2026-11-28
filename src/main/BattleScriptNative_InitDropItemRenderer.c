#include "types.h"
extern void DropItemRenderer_Init(void *);
extern void DropItemRenderer_WaitForLoad(void *, u32);
typedef struct { u32 f0; u8 pad[0x124]; u8 f128[1]; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_InitDropItemRenderer(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    W *w = vmView->f2d0;
    DropItemRenderer_Init(w->f128);
    DropItemRenderer_WaitForLoad(w->f128, w->f0);
    return 2;
}
