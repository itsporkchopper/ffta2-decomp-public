#include "ui_element.h"

typedef struct {
    u32 textPointer;
    u32 w4;
    u32 w8;
    u32 learningPercent : 8;
    s32 learningComplete : 1;
    s32 selectionEnabled : 1;
    s32 isCurrentUnitType : 1;
    s32 learningProgressEnabled : 1;
} PartyMenuUnitTypeRowAccess;


typedef struct {
    u8 pad0[0x7c];
    u32 listChild;
    u8 pad80[0x218 - 0x80];
    PartyMenuUnitTypeRowAccess *rows;
} PartyMenuUnitTypeWindowAccess;

extern void UiList_UpdateSelectedRowMarker(u32, s32, s32);
extern UiElement *UiElement_FindById(s32, s32);
extern void UiText_SetString(UiElement *, u32, s32);
extern void UiText_SetColor(UiElement *, s32);
extern s32 UiColor_Get(s32);
extern void UiElement_SetVisibleWithChildren(UiElement *, u8);
extern void UiElement_SetAssociatedImageWidthPercent(UiElement *, u32);

s32 PartyMenu_UpdateUnitTypeRow(PartyMenuUnitTypeWindowAccess *self, s32 rowElementStorage, s32 unused, s32 rowIndex) {
    PartyMenuUnitTypeRowAccess *row = &self->rows[rowIndex];
    UiElement *element;
    s32 progressVisible = row->learningProgressEnabled;
    if (row->learningComplete) {
        progressVisible = 0;
    }
    UiList_UpdateSelectedRowMarker(self->listChild, unused, rowIndex);
    element = UiElement_FindById(rowElementStorage, 5);
    UiText_SetString(element, row->textPointer, 0);
    if (row->isCurrentUnitType) {
        UiText_SetColor(element, UiColor_Get(0x2a));
        element->dimmed = 0;
    } else {
        UiText_SetColor(element, UiColor_Get(0));
        element->dimmed = !row->selectionEnabled;
    }
    element = UiElement_FindById(rowElementStorage, 7);
    UiElement_SetVisibleWithChildren(element, progressVisible);
    if (progressVisible) {
        UiElement_SetAssociatedImageWidthPercent(element, row->learningPercent);
    }
    UiElement_FindById(rowElementStorage, 0xc)->visible = row->learningComplete;
    return 1;
}
