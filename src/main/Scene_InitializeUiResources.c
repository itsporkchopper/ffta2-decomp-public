#include "types.h"
extern void Text_SelectFontPaletteForScene(s32);
extern void Bg_EnableAllSubScroll(void);
extern void TextObject_InitListsAndInlineIconState(void);
extern void Obj_InitializeListStorage(void);
extern s32 Scene_GetSubmode(void);
extern void Msg_LoadGroup();
extern void HelpWindow_InitializeState(void);
extern void UnitActor_ResetStatusIconState(void);
extern void Graphics_ConfigureFullscreenOverlay();
void Scene_InitializeUiResources(s32 uiResourceMode)
{
    Text_SelectFontPaletteForScene(uiResourceMode);
    Bg_EnableAllSubScroll();
    TextObject_InitListsAndInlineIconState();
    Obj_InitializeListStorage();
    switch (uiResourceMode) {
    case 9:
        Msg_LoadGroup(8, 0x34, 1);
    case 7:
        Msg_LoadGroup(8, 0x25, 1);
        break;
    case 3:
        Msg_LoadGroup(8, 2, 1); Msg_LoadGroup(8, 3, 1); Msg_LoadGroup(8, 0xc, 1); Msg_LoadGroup(8, 0x25, 1); Msg_LoadGroup(8, 0xb, 1);
        HelpWindow_InitializeState();
        break;
    case 2:
        switch (Scene_GetSubmode()) {
        case 0:
            Msg_LoadGroup(8, 2, 1); Msg_LoadGroup(8, 3, 1); Msg_LoadGroup(8, 0xc, 1); Msg_LoadGroup(8, 0x25, 1); Msg_LoadGroup(8, 0xb, 1);
            break;
        case 2:
            Msg_LoadGroup(8, 0x10, 1); Msg_LoadGroup(8, 0x2c, 1); Msg_LoadGroup(8, 4, 1); Msg_LoadGroup(8, 0xd, 1); Msg_LoadGroup(8, 0xb, 1); Msg_LoadGroup(8, 7, 1);
            break;
        case 3:
            Msg_LoadGroup(8, 0x12, 1); Msg_LoadGroup(8, 0x32, 1); Msg_LoadGroup(8, 0xb, 1); Msg_LoadGroup(8, 0x27, 1); Msg_LoadGroup(8, 7, 1); Msg_LoadGroup(8, 2, 1); Msg_LoadGroup(8, 3, 1); Msg_LoadGroup(8, 0x18, 1);
            break;
        case 5:
            Msg_LoadGroup(8, 7, 1); Msg_LoadGroup(8, 0xb, 1); Msg_LoadGroup(8, 0x25, 1);
            break;
        case 4:
            Msg_LoadGroup(8, 7, 1);
            break;
        case 6:
            Msg_LoadGroup(8, 7, 1);
            break;
        case 7:
            Msg_LoadGroup(8, 0x34, 1); Msg_LoadGroup(8, 0x25, 1);
            break;
        case 1:
        case 8:
            break;
        }
        HelpWindow_InitializeState();
        break;
    case 4: case 5: case 6:
        Msg_LoadGroup(8, 4, 1); Msg_LoadGroup(8, 0xd, 1); Msg_LoadGroup(8, 5, 1); Msg_LoadGroup(8, 7, 1);
        if (uiResourceMode == 5) {
            Msg_LoadGroup(8, 0x2c, 1); Msg_LoadGroup(8, 0x10, 1); Msg_LoadGroup(8, 0xb, 1); Msg_LoadGroup(8, 0x36, 1);
        } else if (uiResourceMode == 6) {
            Msg_LoadGroup(8, 0x10, 1); Msg_LoadGroup(8, 0xb, 1); Msg_LoadGroup(8, 0x36, 1);
        } else if (uiResourceMode == 4) {
            Msg_LoadGroup(8, 0x2c, 1); Msg_LoadGroup(8, 0x23, 1);
            Msg_LoadGroup(6, 0x20, 1);
            Msg_LoadGroup(6, 0x21, 1);
            Msg_LoadGroup(6, 0x25, 1);
            Msg_LoadGroup(6, 0xb, 1);
        }
        break;
    case 8:
        Msg_LoadGroup(8, 0x25, 1); Msg_LoadGroup(8, 6, 1); Msg_LoadGroup(8, 0x34, 1);
        break;
    case 10:
        break;
    }
    UnitActor_ResetStatusIconState();
    Graphics_ConfigureFullscreenOverlay(0, 0x4650);
}
