#include "pad.h"
#pragma opt_propagation off
typedef struct { u32 clearsEntryUnitAssignments : 1; u32 closeProcessingActive : 1; u32 rest : 30; } UiEntryUnitGrowthResultsWindowFlags;
typedef struct { s32 clearsEntryUnitAssignments : 1; s32 rest : 31; } UiEntryUnitGrowthResultsInitFlags;
typedef struct { u16 entryId; u16 optionalEntryResourceKey; u8 resultCode; u8 baseGrowthGain; u8 pad[2]; UiEntryUnitGrowthResultsInitFlags initFlags; u32 layoutDataAddress; } UiEntryUnitGrowthResultsInitView;
typedef struct { s32 type; UiEntryUnitGrowthResultsInitView *initialization; u32 id; } UiEntryUnitGrowthResultsMessage;
typedef struct UiEntryUnitGrowthResultsWindowView {
    u8 pad[0x7c];
    u8 lifecyclePhase;
    u8 pad7d[3];
    u16 entryId;
    u16 optionalEntryResourceKey;
    u8 resultCode;
    u8 baseGrowthGain;
    u8 unitResultCount;
    u8 soundPlayerResourceKey;
    u16 inputAndCloseDelayFrames;
    u16 saturatingUpdateCount;
    UiEntryUnitGrowthResultsWindowFlags windowFlags;
    struct UiEntryUnitGrowthResultsWindowView *layoutChild;
    struct UiEntryUnitGrowthResultsWindowView *unitResultChildren[6];
    u32 layoutDataAddress;
    u32 resourceLoadRequest;
} UiEntryUnitGrowthResultsWindowView;
typedef struct { u8 resourceKind; u8 allocationHeapId; u32 resourceKey; } UiEntryGrowthResourceLoadDescriptor;
extern u32 MenuWidget_GetSavedEntryResultCode(u32 entryId);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 ResourceLoad_Start(void *descriptorAddress, u32 descriptorCount, void *receiver);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(void *treeCursor);
extern void *ResourceLoad_GetSoundPlayerByKey(u32 group, u32 key);
extern void SndPlayer_Start(void *player, u32 sequenceId);
extern UiEntryUnitGrowthResultsWindowView *UiWindow_CreateEntryResultsLayoutChild(u32 layoutResourceAddress);
extern void UiWindow_CreateEntryUnitGrowthResults(UiEntryUnitGrowthResultsWindowView *window);
extern void MenuWidget_ClearEntryUnitAssignmentsThunk(u32 entryId);
extern UiEntryUnitGrowthResultsWindowView *UiObj_DestroyIfClosed(UiEntryUnitGrowthResultsWindowView *object);
extern void UiObj_HideTree(void *treeCursor);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern void SndPlayer_FadeVolume(void *player, u32 fadeStepCount, u32 targetVolumePercent);
extern u32 UiObj_RefreshPrimaryImageListPolygonIds(UiEntryUnitGrowthResultsWindowView *object);
extern void UiObj_RefreshImageListPolygonIds(UiEntryUnitGrowthResultsWindowView *object, u32 polygonId);
extern void ResourceLoad_RequestDestroy(u32 loadGroup);
extern s32 Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleEntryUnitGrowthResultsMessage(UiEntryUnitGrowthResultsWindowView *window, UiEntryUnitGrowthResultsMessage *message)
{
    UiEntryGrowthResourceLoadDescriptor loadDescriptors[2];
    u8 touchCoordinates[2];
    UiEntryUnitGrowthResultsInitView *initialization;
    s32 a, b;
    UiEntryUnitGrowthResultsWindowView *childWindow;
    u32 v, childReadyForClose, soundPlayerResourceKey, optionalEntryResourceKey;
    u8 n;
    s32 unitResultIndex;
    switch (message->type) {
    case 1:
        initialization = message->initialization;
        *(u32 *)&window->windowFlags = 0;
        window->entryId = initialization->entryId;
        window->optionalEntryResourceKey = initialization->optionalEntryResourceKey;
        v = initialization->resultCode;
        if (v == 0) v = MenuWidget_GetSavedEntryResultCode(window->entryId);
        window->resultCode = v;
        window->baseGrowthGain = initialization->baseGrowthGain;
        window->windowFlags.clearsEntryUnitAssignments = initialization->initFlags.clearsEntryUnitAssignments;
        window->layoutDataAddress = initialization->layoutDataAddress;
        window->saturatingUpdateCount = 0;
        window->inputAndCloseDelayFrames = 0x38;
        window->layoutChild = 0;
        MI_CpuFill8(window->unitResultChildren, 0, 0x18);
        window->lifecyclePhase = 1;
        n = 0;
        switch (window->resultCode) {
        case 2:
        case 3:
            v = 0x2f;
            break;
        default:
            v = 0x24;
            break;
        }
        window->soundPlayerResourceKey = v;
        soundPlayerResourceKey = ((volatile UiEntryUnitGrowthResultsWindowView *)window)->soundPlayerResourceKey;
        loadDescriptors[0].resourceKind = 8;
        loadDescriptors[0].allocationHeapId = 0xff;
        loadDescriptors[0].resourceKey = soundPlayerResourceKey;
        optionalEntryResourceKey = window->optionalEntryResourceKey;
        n++;
        if (optionalEntryResourceKey != 0) {
            loadDescriptors[1].resourceKind = 0xd;
            loadDescriptors[1].allocationHeapId = 0xff;
            loadDescriptors[1].resourceKey = optionalEntryResourceKey;
            n++;
        }
        window->resourceLoadRequest = ResourceLoad_Start(loadDescriptors, n, window);
        break;
    case 7:
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(window);
        break;
    case 3:
        SndPlayer_Start(ResourceLoad_GetSoundPlayerByKey(window->resourceLoadRequest, window->soundPlayerResourceKey), 0);
        window->layoutChild = UiWindow_CreateEntryResultsLayoutChild(window->layoutDataAddress);
        UiWindow_CreateEntryUnitGrowthResults(window);
        window->lifecyclePhase = 3;
        break;
    case 5:
        if (((s32)(*(u32 *)&window->windowFlags << 31) >> 31) != 0) MenuWidget_ClearEntryUnitAssignmentsThunk(window->entryId);
        window->lifecyclePhase = 4;
        break;
    case 8:
        if (window->saturatingUpdateCount < 0x96) window->saturatingUpdateCount++;
        if (((s32)(*(u32 *)&window->windowFlags << 30) >> 31) == 0) break;
        if (window->inputAndCloseDelayFrames != 0) window->inputAndCloseDelayFrames--;
        window->layoutChild = UiObj_DestroyIfClosed(window->layoutChild);
        if (window->layoutChild != 0) break;
        a = 0;
        goto c1;
    b1:
        window->unitResultChildren[a] = UiObj_DestroyIfClosed(window->unitResultChildren[a]);
        if (window->unitResultChildren[a] != 0) goto d1;
        a++;
    c1:
        if (a < window->unitResultCount) goto b1;
    d1:
        if (window->inputAndCloseDelayFrames == 0 && a == window->unitResultCount) {
            *(u32 *)&window->windowFlags &= ~2;
            UiObj_HideTree(window);
        }
        break;
    case 12:
        if (window->lifecyclePhase != 4) break;
        if (window->inputAndCloseDelayFrames != 0) {
            window->inputAndCloseDelayFrames--;
            break;
        }
        b = Pad_GetPressed();
        a = Touch_GetFlags();
        if (Touch_GetPos(&touchCoordinates[1], &touchCoordinates[0]) != 0) {
            if (a & 2) b = 3;
        }
        if ((b & 3) == 0) break;
        a = 0;
        goto c2;
    b2:
        if (window->unitResultChildren[a] != 0) childReadyForClose = window->unitResultChildren[a]->lifecyclePhase == 4;
        else childReadyForClose = 1;
        if (childReadyForClose == 0) goto d2;
        a++;
    c2:
        b = ((volatile UiEntryUnitGrowthResultsWindowView *)window)->unitResultCount;
        if (a < b) goto b2;
    d2:
        if (a < b) break;
        unitResultIndex = 0;
        n = 5;
        goto c3;
    b3:
        childWindow = window->unitResultChildren[unitResultIndex];
        if (childWindow != 0) {
            childWindow->lifecyclePhase = n;
            UiObj_HideTree(childWindow);
        }
        unitResultIndex++;
    c3:
        if (unitResultIndex < window->unitResultCount) goto b3;
        childWindow = window->layoutChild;
        if (childWindow != 0) {
            childWindow->lifecyclePhase = 5;
            UiObj_HideTree(childWindow);
        }
        *(u32 *)&window->windowFlags |= 2;
        SndPlayer_FadeVolume(ResourceLoad_GetSoundPlayerByKey(window->resourceLoadRequest, window->soundPlayerResourceKey), 0x1e, 0);
        window->inputAndCloseDelayFrames = 0x1e;
        window->lifecyclePhase = 5;
        break;
    case 10:
        a = 0;
        if (window->layoutChild != 0) a = UiObj_RefreshPrimaryImageListPolygonIds(window->layoutChild);
        b = 0;
        goto c4;
    b4:
        if (window->unitResultChildren[b] != 0) UiObj_RefreshImageListPolygonIds(window->unitResultChildren[b], a);
        b++;
    c4:
        if (b < window->unitResultCount) goto b4;
        break;
    case 6:
        window->lifecyclePhase = 6;
        break;
    case 2:
        if (window->resourceLoadRequest != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadRequest);
            window->resourceLoadRequest = 0;
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
