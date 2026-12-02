#include "ui_object.h"

typedef struct UiTextPanelObject {
    UiObj base;
    s32 panelId;
    u8 pad80;
    u8 verticalSlotIndex;
    u16 messageId;
    u8 pad84[3];
    u8 paletteIndex;
    s32 f88_0 : 17;
    s32 inactive : 1;
    s32 f88_18 : 1;
    s32 f88_19 : 1;
    s32 f88_20 : 1;
} UiTextPanelObject;

extern const u8 gUiTextPanelSpecialMessageStringStorage[];

extern void *UiElement_FindById(void *elementStorage, s32 n);
extern void UiText_SetString(void *textElement, const void *text, s32 z);
extern void UiText_SetMessage(void *p, u32 a, s32 z);
extern void UiTextPanel_PositionForMessage(UiTextPanelObject *window, s32 verticalSlotIndex, void *textElement);
extern void UiImage_SetPaletteIndex(void *imageElement, s32 paletteIndex);
extern void UiTextPanel_SetNormalBrightness(UiTextPanelObject *o, s32 flag);
extern void UiObj_ShowTree(UiTextPanelObject *treeCursor);

s32 UiTextPanel_AssignMessageAndShow(UiTextPanelObject *panel, s32 panelId, u8 verticalSlotIndex, u32 messageId)
{
    void *textElement;

    if (panel == 0) return 0;
    panel->panelId = panelId;
    panel->verticalSlotIndex = verticalSlotIndex;
    panel->messageId = messageId;
    panel->f88_20 = 0;
    if (messageId == 0x23dd) panel->f88_20 = 1;
    textElement = UiElement_FindById(&panel->base.elementStorage, 2);
    if ((u16)(messageId + 0x22 + 0xdc00) <= 1) {
        UiText_SetString(textElement, gUiTextPanelSpecialMessageStringStorage, 0);
    } else {
        UiText_SetMessage(textElement, messageId, 0);
    }
    UiTextPanel_PositionForMessage(panel, verticalSlotIndex, textElement);
    if (messageId == 0x23ca || messageId == 0x2339) {
        panel->paletteIndex = 4;
    } else {
        panel->paletteIndex = 0;
    }
    UiImage_SetPaletteIndex(UiElement_FindById(&panel->base.elementStorage, 0), panel->paletteIndex);
    UiImage_SetPaletteIndex(UiElement_FindById(&panel->base.elementStorage, 1), panel->paletteIndex);
    panel->inactive = 0;
    UiTextPanel_SetNormalBrightness(panel, 1);
    UiObj_ShowTree(panel);
    return 1;
}
