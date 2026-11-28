#include "types.h"
typedef struct { u8 pad[0x7e]; u8 entryIndex; u8 entryCount; u16 selectedEntryIdsView[12]; u16 resultGroupEntryId; u8 pad9a[3]; u8 groupSummaryState; u8 pad9e[6]; u32 f0 : 1; u32 f1 : 1; u32 presentGroupAsOne : 1; u32 rest : 29; } UiEntryResultGroupSelectionWindowPrefixView;
typedef struct { u32 f0; u16 entryIds[8]; s32 a : 1; s32 presentGroupAsOne : 1; s32 rest : 30; u8 groupSummaryState; } UiEntryResultGroupSummaryView;
extern s32 MenuWidget_CollectFilteredEntryIdsThunk(s32 filterFlags, void *entryIds, s32 entryLimit);
extern s32 MenuWidget_BuildEntryGroupSummary(u32 entryId, UiEntryResultGroupSummaryView *summary);
extern s32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 entryId);
extern s32 MenuWidget_GetSavedEntryState(u32 entryId);
s32 UiWindow_BuildEntryResultGroupSelection(UiEntryResultGroupSelectionWindowPrefixView *window, s32 mode)
{
    UiEntryResultGroupSummaryView groupSummary;
    u16 *groupEntryIds;
    s32 requiredEntryState;
    s32 groupEntryCount;
    s32 groupEntryIndex;
    s32 entryFilterFlags;
    if (mode != 0) {
        entryFilterFlags = 0x4000;
        requiredEntryState = 0;
    } else {
        entryFilterFlags = 0x400;
        requiredEntryState = 0xa;
    }
    window->entryIndex = 0;
    window->entryCount = 0;
    window->f0 = 0;
    window->f1 = 0;
    window->presentGroupAsOne = 0;
    if (MenuWidget_CollectFilteredEntryIdsThunk(entryFilterFlags, &window->resultGroupEntryId, 1) == 0) return 0;
    groupEntryCount = MenuWidget_BuildEntryGroupSummary(window->resultGroupEntryId, &groupSummary);
    window->groupSummaryState = groupSummary.groupSummaryState;
    if (groupEntryCount == 1) {
        window->entryCount = 1;
        window->selectedEntryIdsView[0] = window->resultGroupEntryId;
        window->f1 = 1;
        goto done;
    }
    groupEntryIndex = 0;
    groupEntryIds = groupSummary.entryIds;
    goto cond;
body:
    if (mode != 0) {
        if (MenuWidget_IsEntryInStatesSevenEightOrTwelve(groupEntryIds[groupEntryIndex]) == 0) goto next;
    } else {
        if (requiredEntryState != MenuWidget_GetSavedEntryState(groupEntryIds[groupEntryIndex])) goto next;
    }
    window->selectedEntryIdsView[window->entryCount] = groupEntryIds[groupEntryIndex];
    window->entryCount = window->entryCount + 1;
next:
    groupEntryIndex++;
cond:
    if (groupEntryIndex < groupEntryCount) goto body;
    window->f0 = 1;
    if (groupSummary.a == 0) window->f1 = 1;
    window->presentGroupAsOne = groupSummary.presentGroupAsOne;
done:
    return 1;
}
