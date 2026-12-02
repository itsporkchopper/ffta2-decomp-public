#include "types.h"
extern void DropItemRenderer_Destroy(void *);
typedef struct { u8 pad[0x128]; u8 f128[1]; } W;
#include "script_vm.h"
s32 BattleScriptNative_DestroyDropItemRenderer(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    DropItemRenderer_Destroy(((W *)vmView->clientContext)->f128);
    return 2;
}
