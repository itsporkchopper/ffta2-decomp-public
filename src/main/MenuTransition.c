#include "types.h"

s32 gMenuTransitionBlackFadeEnabled = 1;
extern struct {
    u32 reserved[2];
    u32 transitionActive;
    u32 completionHold;
} gMenuGraphicsControl;

typedef struct {
    u32 pad[2];
    s32 mode;
    void (*yieldCallback)(s32);
} MenuTransitionTaskPrefixView;


#define XC2(a, b) a##b
#define XC(a, b) XC2(a, b)
#define WAIT_Z(f) goto XC(c, __LINE__); XC(b, __LINE__): task->yieldCallback(1); XC(c, __LINE__): if (f() == 0) goto XC(b, __LINE__)
#define WAIT_NZ(f) goto XC(c, __LINE__); XC(b, __LINE__): task->yieldCallback(1); XC(c, __LINE__): if (f() != 0) goto XC(b, __LINE__)

extern s32 Graphics_IsScreenFadeComplete(s32);
extern s32 Graphics_GetScreenBlendBrightness(s32);
extern void Graphics_FadeToBlack(s32, s32);
extern void Graphics_FadeToWhite(s32, s32);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern void Graphics_RequestWhiteModeFadeIn(s32, s32);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_StopSceneTask(void);
extern void MenuGraphics_StartSceneTask(void);
extern void Bg_ConfigureSubLayout(s32);
extern void MenuTransition_StartUnitView(void);
extern void MenuTransition_RestoreMenuAfterUnitView(void);
extern void MenuTransition_StartItemView(void);
extern void MenuTransition_RestoreMenuAfterItemView(void);
extern void MenuTransition_RestoreMenuAfterItemInfoResourcesRelease(void);
extern s32 MenuGraphics_IsSubDisplayStateSeven(void);
extern s32 MenuGraphics_IsSubScreenMenuTaskReady(void);
extern void ItemInfo_StartItemViewTask(void);
extern void ItemInfo_StopItemView(void);
extern s32 ItemInfo_IsReady(void);
extern s32 ItemInfo_IsTaskActive(void);
extern void ItemInfo_StartUnitTypeEquipmentPermissionViewTask(void);
extern void ItemInfo_StopUnitTypeEquipmentPermissionView(void);
extern void ItemInfo_StopUnitView(void);
extern void ItemInfo_StartUnitViewTask(void);
extern void Shop_OpenSelectedPreview(void);
extern s32 Shop_IsPreviewReady(void);
extern void Shop_StopSubDisplayPreview(void);

void MenuTransition_RunTask(MenuTransitionTaskPrefixView *task)
{
    s32 mode = task->mode;
    goto c0;
b0:
    task->yieldCallback(1);
c0:
    if (Graphics_IsScreenFadeComplete(2) == 0) goto b0;
    if (Graphics_GetScreenBlendBrightness(2) != 0) goto b0;
    if (gMenuTransitionBlackFadeEnabled != 0) {
        Graphics_FadeToBlack(2, 0xa);
    } else {
        Graphics_FadeToWhite(2, 0xa);
    }
    goto c3;
b3:
    task->yieldCallback(1);
c3:
    if (Graphics_IsScreenFadeComplete(2) == 0) goto b3;
    MenuGraphics_ResetSubDisplay();
    switch (mode) {
    case 0:
        MenuTransition_StartUnitView();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 1:
        MenuTransition_RestoreMenuAfterUnitView();
        WAIT_Z(MenuGraphics_IsSubDisplayStateSeven);
        break;
    case 2:
        MenuTransition_StartItemView();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 3:
        MenuTransition_RestoreMenuAfterItemView();
        WAIT_Z(MenuGraphics_IsSubDisplayStateSeven);
        break;
    case 4:
        MenuTransition_RestoreMenuAfterItemInfoResourcesRelease();
        WAIT_Z(MenuGraphics_IsSubDisplayStateSeven);
        break;
    case 5:
        MenuGraphics_StopSceneTask();
        ItemInfo_StartItemViewTask();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 6:
        ItemInfo_StopItemView();
        Bg_ConfigureSubLayout(2);
        MenuGraphics_StartSceneTask();
        WAIT_Z(MenuGraphics_IsSubScreenMenuTaskReady);
        break;
    case 7:
        ItemInfo_StopItemView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Bg_ConfigureSubLayout(4);
        ItemInfo_StartUnitTypeEquipmentPermissionViewTask();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 8:
        ItemInfo_StopUnitTypeEquipmentPermissionView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Bg_ConfigureSubLayout(4);
        ItemInfo_StartItemViewTask();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 9:
        ItemInfo_StopUnitTypeEquipmentPermissionView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Bg_ConfigureSubLayout(2);
        MenuGraphics_StartSceneTask();
        WAIT_Z(MenuGraphics_IsSubScreenMenuTaskReady);
        break;
    case 10:
        MenuGraphics_StopSceneTask();
        Bg_ConfigureSubLayout(4);
        Shop_OpenSelectedPreview();
        WAIT_Z(Shop_IsPreviewReady);
        break;
    case 11:
        Shop_StopSubDisplayPreview();
        Bg_ConfigureSubLayout(2);
        MenuGraphics_StartSceneTask();
        WAIT_Z(MenuGraphics_IsSubScreenMenuTaskReady);
        break;
    case 12:
        Shop_StopSubDisplayPreview();
        ItemInfo_StartItemViewTask();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 13:
        ItemInfo_StopItemView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Shop_OpenSelectedPreview();
        WAIT_Z(Shop_IsPreviewReady);
        break;
    case 14:
        ItemInfo_StopUnitTypeEquipmentPermissionView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Bg_ConfigureSubLayout(4);
        Shop_OpenSelectedPreview();
        WAIT_Z(Shop_IsPreviewReady);
        break;
    case 15:
        ItemInfo_StopUnitView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Bg_ConfigureSubLayout(4);
        ItemInfo_StartUnitTypeEquipmentPermissionViewTask();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 16:
        ItemInfo_StopUnitTypeEquipmentPermissionView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Bg_ConfigureSubLayout(4);
        ItemInfo_StartUnitViewTask();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 17:
        ItemInfo_StopUnitView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Bg_ConfigureSubLayout(4);
        ItemInfo_StartItemViewTask();
        WAIT_Z(ItemInfo_IsReady);
        break;
    case 18:
        ItemInfo_StopItemView();
        WAIT_NZ(ItemInfo_IsTaskActive);
        task->yieldCallback(1);
        Bg_ConfigureSubLayout(4);
        ItemInfo_StartUnitViewTask();
        WAIT_Z(ItemInfo_IsReady);
        break;
    }
    goto e1;
b1:
    task->yieldCallback(1);
e1:
    if (gMenuGraphicsControl.completionHold != 0) goto b1;
    if (gMenuTransitionBlackFadeEnabled != 0) {
        Graphics_RequestBlackModeFadeIn(2, 0xa);
    } else {
        Graphics_RequestWhiteModeFadeIn(2, 0xa);
        gMenuTransitionBlackFadeEnabled = 1;
    }
    goto e2;
b2:
    task->yieldCallback(1);
e2:
    if (Graphics_IsScreenFadeComplete(2) == 0) goto b2;
    gMenuGraphicsControl.transitionActive = 0;
}

extern MenuTransitionTaskPrefixView *Task_Create(s32 heapId, void *entryPoint, u32 stackSize, u32 taskId);
s32 MenuTransition_Start(u32 transitionMode, MenuTransitionTaskPrefixView *task)
{
    if (gMenuGraphicsControl.transitionActive != 0) {
        return 0;
    }
    gMenuGraphicsControl.transitionActive = 1;
    if (task == 0) {
        MenuTransitionTaskPrefixView *createdTask = Task_Create(3, MenuTransition_RunTask, 0x1000, 0xbc);
        createdTask->mode = (s32)transitionMode;
    } else {
        task->mode = (s32)transitionMode;
        MenuTransition_RunTask(task);
    }
    return 1;
}

s32 MenuTransition_IsIdle(void)
{
    return gMenuGraphicsControl.transitionActive == 0;
}

void MenuTransition_SetCompletionHold(u32 completionHold)
{
    gMenuGraphicsControl.completionHold = completionHold;
}

void MenuTransition_SetBlackFadeEnabled(u32 blackFadeEnabled)
{
    gMenuTransitionBlackFadeEnabled = (s32)blackFadeEnabled;
}
