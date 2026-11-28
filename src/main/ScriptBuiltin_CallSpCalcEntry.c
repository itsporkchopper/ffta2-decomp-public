#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinCallSpCalcEntryArgumentFormat[];
extern s32 BattleCalc_RunSpCalcProgram(s32, Vt *);
s32 ScriptBuiltin_CallSpCalcEntry(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinCallSpCalcEntryArgumentFormat, &a);
    vmView->f208 = BattleCalc_RunSpCalcProgram(a, Battle_GetContext()->vt);
    return 2;
}
