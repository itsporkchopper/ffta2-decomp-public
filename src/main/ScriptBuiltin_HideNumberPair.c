#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern void UiWindow_HideNumberPair(void);
s32 ScriptBuiltin_HideNumberPair(void *vmContext, u32 functionId)
{
    UiWindow_HideNumberPair();
    return 2;
}
