#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern const char gEventScriptSignalTextureReleaseNameStorage[], gEventScriptSignalTextureLoadNameStorage[];
extern s32 UiTexture_FindByName(const char *s);
extern void UiTexture_Release(void);
extern void UiTexture_GetOrLoad(u32 a, const char *b, u32 c, u32 d);
extern void UiResource_AreLoadsComplete(void);
s32 EventScript_OpLoadOrReleaseSignalTexture(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
    if (command[2] != 0) {
        UiTexture_FindByName(gEventScriptSignalTextureReleaseNameStorage);
        UiTexture_Release();
    } else {
        UiTexture_GetOrLoad(0, gEventScriptSignalTextureLoadNameStorage, 3, 0);
        scriptView->f1c = UiResource_AreLoadsComplete;
        return 0x15;
    }
    return 0x10;
}
