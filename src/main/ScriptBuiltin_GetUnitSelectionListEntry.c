#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinGetUnitSelectionListEntryArgumentFormat[];
extern s32 MenuGraphics_GetUnitStripUnitByWrappedIndex(s32);
s32 ScriptBuiltin_GetUnitSelectionListEntry(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetUnitSelectionListEntryArgumentFormat, &a);
    vmView->f208 = MenuGraphics_GetUnitStripUnitByWrappedIndex((u8)a);
    return 2;
}
