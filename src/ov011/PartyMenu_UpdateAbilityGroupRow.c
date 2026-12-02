#include "ui_element.h"

typedef struct {
    u32 labelText;
    u16 h4;
    u16 h6;
    u32 id : 16;
    u32 learningPercent : 8;
    s32 learningComplete : 1;
    s32 selectable : 1;
    s32 learningProgressEnabled : 1;
    s32 f27 : 1;
    u32 rest : 4;
} PartyMenuAbilityGroupRowAccess;


typedef struct {
    u8 pad0[0x7c];
    void *listChild;
    u8 pad80[0x218 - 0x80];
    PartyMenuAbilityGroupRowAccess *rows;
} PartyMenuAbilityGroupWindowAccess;

extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern UiElement *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern s32 UiColor_Get(s32);
extern void UiText_SetColor(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, s32);
extern void UiElement_SetAssociatedImageWidthPercent(void *, s32);

s32 PartyMenu_UpdateAbilityGroupRow(PartyMenuAbilityGroupWindowAccess *self, void *rowElementStorage, s32 unused, s32 rowIndex) {
    PartyMenuAbilityGroupRowAccess *groupRow = &self->rows[rowIndex];
    UiElement *element;
    s32 progressVisible;
    progressVisible = groupRow->learningProgressEnabled;
    if (groupRow->learningComplete) {
        progressVisible = 0;
    }
    UiList_UpdateSelectedRowMarker(self->listChild, unused, rowIndex);
    element = UiElement_FindById(rowElementStorage, 5);
    UiText_SetString(element, groupRow->labelText, 0);
    if (!groupRow->selectable && !groupRow->f27) {
        element->dimmed = 1;
    } else {
        element->dimmed = 0;
    }
    if (!groupRow->selectable && groupRow->f27) {
        UiText_SetColor(element, UiColor_Get(0x2a));
    } else {
        UiText_SetColor(element, UiColor_Get(0));
    }
    element = UiElement_FindById(rowElementStorage, 8);
    UiElement_SetVisibleWithChildren(element, (u8)progressVisible);
    if (progressVisible != 0) {
        UiElement_SetAssociatedImageWidthPercent(element, groupRow->learningPercent);
    }
    element = UiElement_FindById(rowElementStorage, 0xd);
    element->visible = groupRow->learningComplete;
    UiElement_SetVisibleWithChildren(UiElement_FindById(rowElementStorage, 0xe), 0);
    return 1;
}
