#include "types.h"
extern u32 DropItemRenderer_CreateInstance(void *);
typedef struct { u8 pad[0x128]; u8 f128[1]; } W;
#include "script_vm.h"
s32 BattleScriptNative_CreateDropItemInstance(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = DropItemRenderer_CreateInstance(((W *)vmView->clientContext)->f128);
    return 2;
}
