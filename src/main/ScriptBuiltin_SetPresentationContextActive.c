#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetPresentationContextActiveArgumentFormat[];
extern void BattleVisual_BeginPresentationContext(s32, s32, s32);
extern void BattleVisual_EndPresentationContext(s32, s32, s32, s32, s32);
s32 ScriptBuiltin_SetPresentationContextActive(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetPresentationContextActiveArgumentFormat, &b);
    if (b != 0) {
        BattleVisual_BeginPresentationContext(Battle_GetContext(), 0, *(s32 *)(Battle_GetContext() + 0xc90c));
    } else {
        BattleVisual_EndPresentationContext(Battle_GetContext(), *(s32 *)(Battle_GetContext() + 0xc90c), 0, 0, 0);
    }
    return 2;
}
