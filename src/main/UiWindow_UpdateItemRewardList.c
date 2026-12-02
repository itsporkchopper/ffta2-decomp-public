#include "pad.h"
typedef struct UiItemRewardListView UiItemRewardListView;
struct UiItemRewardListView { u8 pad0[0x7c]; u8 lifecycleState; u8 pad7d[3]; u16 h80; u16 waitFrames; u8 createdRowCount; u8 rewardCount; u16 rewardItemIds[3]; u8 pad8c[4]; UiItemRewardListView *indicator; UiItemRewardListView *rowWindows[3]; u32 layoutResource; u32 resourceLoadGroup; };
extern u32 ResourceLoad_GetSoundPlayerByKey(u32 group, s32 key);
extern u32 ResourceLoad_GetItemIconTexture(u32 group);
extern void SndPlayer_Start(u32 player, s32 sequenceId);
extern void SndPlayer_FadeVolume(u32 player, s32 fadeStepCount, s32 targetVolumePercent);
extern UiItemRewardListView *UiWindow_CreateItemRewardIndicator(u32 layoutResource);
extern s32 UiWindow_IsItemRewardRowLoadComplete(UiItemRewardListView *rowWindow);
extern UiItemRewardListView *UiWindow_CreateItemRewardRow(u8 rowIndex, u16 itemId, u32 itemIconTexture, u32 layoutResource);
extern void UiWindow_RequestItemRewardRowHide(UiItemRewardListView *rowWindow, u32 hideCountdown);
extern UiItemRewardListView *UiObj_DestroyIfClosed(UiItemRewardListView *object);
extern void UiObj_HideTree(UiItemRewardListView *treeCursor);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);

static inline s32 done(UiItemRewardListView *childWindow)
{
    if (childWindow != 0) return childWindow->lifecycleState == 4;
    return 1;
}

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void UiWindow_UpdateItemRewardList(UiItemRewardListView *listWindow)
{
    s32 i;
    s32 rewardCount;
    u32 r6;
    u32 r4;
    u8 touchX;
    u8 touchY;
    if (listWindow->lifecycleState >= 6) return;
    if (listWindow->h80 < 0xffff) listWindow->h80 = listWindow->h80 + 1;
    if (listWindow->waitFrames != 0) listWindow->waitFrames = listWindow->waitFrames - 1;
    if (listWindow->waitFrames != 0) return;
    switch (listWindow->lifecycleState) {
    case 3:
        if (listWindow->indicator == 0) {
            SndPlayer_Start(ResourceLoad_GetSoundPlayerByKey(listWindow->resourceLoadGroup, 0x2f), 0);
            listWindow->h80 = 0;
            listWindow->indicator = UiWindow_CreateItemRewardIndicator(listWindow->layoutResource);
            listWindow->waitFrames = 0x10;
            return;
        }
        if (listWindow->createdRowCount != 0) {
            if (UiWindow_IsItemRewardRowLoadComplete(listWindow->rowWindows[listWindow->createdRowCount - 1]) == 0) return;
        }
        r4 = ResourceLoad_GetItemIconTexture(listWindow->resourceLoadGroup);
        listWindow->rowWindows[listWindow->createdRowCount] = UiWindow_CreateItemRewardRow(listWindow->createdRowCount, listWindow->rewardItemIds[listWindow->createdRowCount], r4, listWindow->layoutResource);
        listWindow->createdRowCount++;
        if (listWindow->createdRowCount != listWindow->rewardCount) {
            listWindow->waitFrames = 8;
            return;
        }
        listWindow->waitFrames = 0x3c;
        listWindow->waitFrames = listWindow->waitFrames - 0x10;
        listWindow->waitFrames = listWindow->waitFrames - ((listWindow->rewardCount - 1) << 3);
        listWindow->lifecycleState = 4;
        break;
    case 4:
        if (done(listWindow->indicator) == 0) return;
        i = 0;
        goto c1;
    b1:
        if (done(listWindow->rowWindows[i]) == 0) goto e1;
        i++;
    c1:
        rewardCount = listWindow->rewardCount;
        if (i < rewardCount) goto b1;
    e1:
        if (i < rewardCount) return;
        r6 = Pad_GetPressed();
        r4 = Touch_GetFlags();
        if (Touch_GetPos(&touchX, &touchY) != 0) {
            if (r4 & 2) r6 = 3;
        }
        if ((r6 & 3) == 0) return;
        if (listWindow->indicator != 0) UiObj_HideTree(listWindow->indicator);
        i = 0;
        r6 = 0;
        goto c2;
    b2:
        UiWindow_RequestItemRewardRowHide(listWindow->rowWindows[i], r6);
        i++;
    c2:
        if (i < listWindow->rewardCount) goto b2;
        SndPlayer_FadeVolume(ResourceLoad_GetSoundPlayerByKey(listWindow->resourceLoadGroup, 0x2f), 0x1e, 0);
        listWindow->waitFrames = 0x1e;
        listWindow->lifecycleState = 5;
        break;
    case 5:
        if (listWindow->indicator != 0) {
            listWindow->indicator = UiObj_DestroyIfClosed(listWindow->indicator);
            if (listWindow->indicator != 0) return;
        }
        i = 0;
        goto c3;
    b3:
        if (listWindow->rowWindows[i] != 0) {
            listWindow->rowWindows[i] = UiObj_DestroyIfClosed(listWindow->rowWindows[i]);
            if (listWindow->rowWindows[i] != 0) goto e3;
        }
        i++;
    c3:
        if (i < listWindow->rewardCount) goto b3;
    e3:
        if (i < listWindow->rewardCount) return;
        UiObj_HideTree(listWindow);
        break;
    }
}
