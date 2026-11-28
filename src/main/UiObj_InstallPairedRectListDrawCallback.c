#include "types.h"
typedef struct { u8 pad[0xdc]; u32 pairedRectTextureAddress; } UiPairedRectCallbackInstallPrefixView;
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 EventScript_GetChoiceFaceTexture(void);
extern void UiElement_SetDrawCallback(void *element, void *drawCallback, void *callbackData, s32 callbackFlags);
extern void UiObj_DrawPairedRectList();
void UiObj_InstallPairedRectListDrawCallback(UiPairedRectCallbackInstallPrefixView *object)
{
    void *callbackElement = UiElement_FindById((u8 *)object + 0x24, 0x22);
    object->pairedRectTextureAddress = EventScript_GetChoiceFaceTexture();
    UiElement_SetDrawCallback(callbackElement, UiObj_DrawPairedRectList, object, 2);
}
