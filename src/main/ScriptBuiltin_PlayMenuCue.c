#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinMenuCueArgumentFormat[];
extern void func_0203b700(s32);
s32 ScriptBuiltin_PlayMenuCue(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinMenuCueArgumentFormat, &a);
    func_0203b700(a);
    return 2;
}
