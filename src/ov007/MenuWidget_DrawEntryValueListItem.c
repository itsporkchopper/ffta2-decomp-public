#pragma opt_propagation off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } B;

extern B *UiElement_FindById(void *p, u32 i);
extern u8 *SystemData_GetMenuEntryDefinition(u32 id);
extern u32 MenuWidget_IsEntryFlagSet(u32 id);
extern void UiText_SetMessage(B *b, u32 id, u32 z);
extern void UiNumber_SetValue(B *b, u32 a, u32 v);
extern u32 MenuWidget_GetSavedEntryState(u32 id);
extern u32 MenuWidget_GetSavedEntryDisplayValue(u32 id);
extern u32 MenuWidget_GetEntryRequiredAmount(u32 id, u32 a);
extern void UiImage_SetTextureRectIndex(B *b, u32 v);
extern u32 MenuWidget_IsEntryDispatchAllowed(u32 id);
extern u32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32 id);
extern u8 gMenuWidgetEntryValueZeroPlaceholderElementIds[];
extern u32 data_ov007_02142970[];

u32 MenuWidget_DrawEntryValueListItem(u8 *p, void *l, u32 unused, u32 idx)
{
    B *b;
    u32 id;
    u8 *info;
    u32 v;
    s32 i;
    id = ((u16 *)*(u32 *)(p + 0x90))[idx];
    info = SystemData_GetMenuEntryDefinition(id);
    if (info == 0) {
        return 0;
    }
    b = UiElement_FindById(l, 4);
    b->f = MenuWidget_IsEntryFlagSet(id) != 0;
    b = UiElement_FindById(l, 5);
    UiText_SetMessage(b, (u16)(id + 0x1770), 0);
    b = UiElement_FindById(l, 7);
    UiNumber_SetValue(b, 0, info[2]);
    if (MenuWidget_GetSavedEntryState(id) == 2) {
        v = info[0x10];
    } else {
        v = MenuWidget_GetSavedEntryDisplayValue(id);
    }
    if (v != 0) {
        b = UiElement_FindById(l, 0xa);
        UiNumber_SetValue(b, 0, v);
    } else {
        i = 0;
        goto cond;
body:
        b = UiElement_FindById(l, gMenuWidgetEntryValueZeroPlaceholderElementIds[i]);
        UiImage_SetTextureRectIndex(b, 0x23);
        i++;
cond:
        if ((u32)i < 3) goto body;
    }
    v = 0;
    b = UiElement_FindById(l, 6);
    b->f = v;
    switch (p[0x88]) {
    case 1:
    case 2:
    case 3:
    case 6:
        v = MenuWidget_GetEntryRequiredAmount(id, data_ov007_02142970[1]);
        b = UiElement_FindById(l, 0xe);
        UiNumber_SetValue(b, 0, v);
        break;
    case 4:
    case 5:
        if (MenuWidget_IsEntryDispatchAllowed(id) != 0) {
            b = UiElement_FindById(l, 0x13);
            b->f = 1;
            UiImage_SetTextureRectIndex(b, 8);
            if (MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(id) != 0) {
                UiImage_SetTextureRectIndex(b, 7);
            }
        }
        break;
    }
    return 1;
}
#pragma opt_propagation reset
