#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinRequestUnitStripSelectionArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 MenuGraphics_RequestUnitSelection(void);
s32 ScriptBuiltin_RequestUnitStripSelection(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinRequestUnitStripSelectionArgumentFormat, &a);
    if (a != 0) self->f208 = MenuGraphics_RequestUnitSelection();
    return 2;
}
