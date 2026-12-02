#include "event_script_context.h"
#include "ui_texture_cache.h"
extern const char gEventScriptSignalTextureReleaseNameStorage[], gEventScriptSignalTextureLoadNameStorage[];
extern UiTextureCacheEntry *UiTexture_FindByName(s32 nameAddress);
extern void UiTexture_Release(UiTextureCacheEntry *texture);
extern void UiTexture_GetOrLoad(u32 a, const char *name, u32 pixelHeapSelector, u32 reservedPixelByteCount);
extern s32 UiResource_AreLoadsComplete(void);
s32 EventScript_OpLoadOrReleaseSignalTexture(EventScriptContext *opcodeContext, u8 *command) {
    if (command[2] != 0) {
        UiTexture_Release(
            UiTexture_FindByName((s32)gEventScriptSignalTextureReleaseNameStorage));
    } else {
        UiTexture_GetOrLoad(0, gEventScriptSignalTextureLoadNameStorage, 3, 0);
        opcodeContext->waitPredicate = UiResource_AreLoadsComplete;
        return 0x15;
    }
    return 0x10;
}
