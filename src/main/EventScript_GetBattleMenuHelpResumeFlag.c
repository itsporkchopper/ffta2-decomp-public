#include "types.h"
typedef struct { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 battleMenuHelpResumeFlag : 1; } EventScriptSignedSceneControlFlagsView;
typedef struct { u32 a0; u32 a1; u32 a2; void *f0c; u32 f10; u32 p14[3]; u32 f20; u32 f24; EventScriptSignedSceneControlFlagsView sceneControlFlags; u16 f2c; u16 f2e; u16 f30; u16 p32; u16 f34; u8 p36; u8 f37; u8 f38; u8 f39; u8 f3a; u8 f3b; u8 f3c; } EventScriptSignedFlagsStatePrefixView;
extern EventScriptSignedFlagsStatePrefixView gEventScriptState;
s32 EventScript_GetBattleMenuHelpResumeFlag(void)
{
    return gEventScriptState.sceneControlFlags.battleMenuHelpResumeFlag;
}
