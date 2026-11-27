#include "types.h"

typedef struct A {
    u8 pad[0x24];
    u8 o24[0x58];
    struct A *p7c;
    u8 o80[4];
} A;

typedef struct {
    u32 pad[5];
    A *listController;
} ListElementAccess;

typedef struct {
    u32 layoutHandle;
} SaveMenuLayoutAccess;

extern SaveMenuLayoutAccess *gSaveMenu;
extern void *UiElements_BuildFromLayout(void *p, u32 a, u32 b, void *o);
extern ListElementAccess *UiElement_FindById(void *p, u32 i);
extern void UiList_InitHitRects(void *a, void *b, u32 c, u32 d);
extern u32 SaveMenu_GetMode(void);
extern void SaveMenu_SetLeadingImageColorIndices(void *a);
extern void UiText_SetMessage(void *w, u16 s, u32 z);
extern void UiList_SetItemDrawCallback(void *p, void *f);
extern void UiObj_ShowTree(void *p);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void HitRects_Register(void *p);
extern void HitRects_Unregister(void *p);
extern void UiTextPanel_HideById(u32 v);
extern void UiElements_ClearTextUploadMarks(void *p);
extern void SaveMenu_UpdateSlotRow(void);

u32 SaveMenu_HandleWindowMessage(A *windowObject, u32 *message)
{
    u32 layoutHandle;
    ListElementAccess *w;
    u32 headerMessageId;

    switch (*message) {
    case 1:
        layoutHandle = gSaveMenu->layoutHandle;
        if (windowObject != 0) {
            UiElements_BuildFromLayout(windowObject->o24, layoutHandle, 0, windowObject);
        }
        windowObject->p7c = UiElement_FindById(windowObject->o24, 0x10)->listController;
        UiList_InitHitRects(windowObject->p7c, windowObject->o80, 0x38, 0);
        w = UiElement_FindById(windowObject->o24, 0xe);
        switch (SaveMenu_GetMode()) {
        case 0:
        case 3:
            headerMessageId = 0xcb8d;
            SaveMenu_SetLeadingImageColorIndices(UiElement_FindById(windowObject->o24, 0));
            break;
        case 1:
        case 2:
            headerMessageId = 0xcb8e;
            break;
        }
        UiText_SetMessage(w, headerMessageId, 0);
        UiList_SetItemDrawCallback(windowObject->p7c, SaveMenu_UpdateSlotRow);
        UiObj_ShowTree(windowObject);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 1, 0x23de, 0);
        break;
    case 5:
        HitRects_Register(windowObject->o80);
        break;
    case 4:
        HitRects_Unregister(windowObject->o80);
        UiTextPanel_HideById(1);
        break;
    case 8:
        if (windowObject->p7c != 0 && windowObject->p7c->p7c != 0) {
            UiElements_ClearTextUploadMarks(windowObject->p7c->p7c->o24);
        }
        break;
    }
    return 0;
}
