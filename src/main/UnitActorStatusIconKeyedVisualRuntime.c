#include "unit_actor_status_icon_animation.h"
#include "unit_data.h"
#include "file_entry_slot.h"
#include "menu_graphics_keyed_visual_storage.h"

typedef struct {
    u8 statusFlag;
    u8 iconIndex;
    u8 paletteIndex;
} UnitActorStatusIconMapEntry;

typedef struct {
    u8 active;
    u8 pad1[3];
    u32 unitAddress;
    UnitActorStatusIconAnimation animation;
} UnitActorStatusIconEntry;

typedef struct {
    UnitActorStatusIconEntry entries[12];
    u8 fadeMode;
    s8 polygonAlpha;
    u8 selectionRebuildRequested : 1;
    u8 resetTail;
} UnitActorStatusIconState;

extern UnitActorStatusIconState gUnitActorFirstStatusIconEntryActive;
extern UnitActorStatusIconMapEntry gUnitActorFirstStatusIconFlag[24];
extern u8 gUnitActorFirstStatusIconUnit[];

s32 UnitActor_GetStatusIconIndex(u32 statusFlag, void *unit);

typedef struct {
    u8 pad0[6];
    u8 textureFormat;
    u8 pad7[0x10 - 7];
    u8 textureWidthSizeCode;
    u8 textureHeightSizeCode;
    u16 paletteByteCount;
    u8 pad14[0x38 - 0x14];
    u32 textureAddress;
} UiTextureView;

typedef struct {
    u16 textureX;
    u16 textureY;
    u16 widthPixels;
    u16 heightPixels;
} UiTextureRect;

extern char gMenuGraphicsIconAnimationIndexPathStorage[];
extern void *FileEntry_Open(u32 pathAddress);
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern void *Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
extern void FileEntry_ReadBlocking(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount);
extern void FileEntry_Close(FileEntrySlot *entry);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 DualScreen3D_IsEnabled(void);
extern char gUnitActorStatusIconTextureKeyStorage[];
extern UiTextureView *UiTexture_FindByName(char *textureKey);
extern u32 UiTexture_GetPaletteAddress(UiTextureView *texture, s32 paletteSlotIndex);
extern UiTextureRect *UiTexture_GetRect(UiTextureView *texture, s32 rectIndex);
extern s32 Map_IsInitialized(void);
extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern void UnitActor_GetRenderPositionByUnit(u32 unit, s16 *positionOut);
extern u32 Unit_TestFlagSafe(void *unit, u32 flagIndex);
extern s32 _s32_div_f(s32 a, s32 b);
extern const s16 gFxSinCosTable[];
extern void UnitActor_SelectNextStatusIcon(u8 *selectedStatusFlag, u32 *bits);
extern u8 *Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern u8 gUnitActorFirstStatusIconIndex[];
extern u8 gUnitActorStatusIconMappingTailStorage[];
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void *Battle_GetContext(void);

#pragma opt_strength_reduction off

u8 UnitActor_GetStatusIconPaletteSelector(u32 statusFlag)
{
    u32 mapRowIndex = 0;
    goto cond;
body:
    if (statusFlag == gUnitActorFirstStatusIconFlag[mapRowIndex].statusFlag) {
        return gUnitActorFirstStatusIconFlag[mapRowIndex].paletteIndex;
    }
    mapRowIndex++;
cond:
    if (gUnitActorFirstStatusIconFlag[mapRowIndex].statusFlag != 0x49) {
        goto body;
    }
    return 0;
}
#pragma opt_strength_reduction reset

void MenuGraphics_LoadIconAnimationIndex(void)
{
    FileEntrySlot *fileEntry;
    s32 fileSize;
    gMenuGraphicsIconAnimationIndexStorage.archiveIndexAuxiliaryState = 0;
    gMenuGraphicsIconAnimationIndexStorage.archiveIndex = 0;
    fileEntry = FileEntry_Open((u32)gMenuGraphicsIconAnimationIndexPathStorage);
    fileSize = FileEntry_GetSize(fileEntry);
    gMenuGraphicsIconAnimationIndexStorage.archiveIndex = Mem_AllocFromHeap(0, fileSize, 6, 0);
    FileEntry_ReadBlocking(fileEntry, (u32)gMenuGraphicsIconAnimationIndexStorage.archiveIndex, fileSize);
    FileEntry_Close(fileEntry);
}

void UnitActor_ResetStatusIconState(void)
{
    MI_CpuFill8(&gUnitActorFirstStatusIconEntryActive, 0, 0x1b4);
    gUnitActorFirstStatusIconEntryActive.selectionRebuildRequested = 1;
}

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void UnitActor_UpdateStatusIconState(void)
{
    s32 statusIconEntryIndex;
    if (DualScreen3D_IsEnabled() != 0) {
        return;
    }
    if (gUnitActorFirstStatusIconEntryActive.fadeMode == 0) {
        gUnitActorFirstStatusIconEntryActive.polygonAlpha = 0x1f;
    } else if (gUnitActorFirstStatusIconEntryActive.fadeMode == 1) {
        gUnitActorFirstStatusIconEntryActive.polygonAlpha = gUnitActorFirstStatusIconEntryActive.polygonAlpha - 2;
        if (gUnitActorFirstStatusIconEntryActive.polygonAlpha <= 1) {
            gUnitActorFirstStatusIconEntryActive.polygonAlpha = 1;
        }
    } else if (gUnitActorFirstStatusIconEntryActive.fadeMode == 2) {
        gUnitActorFirstStatusIconEntryActive.polygonAlpha = gUnitActorFirstStatusIconEntryActive.polygonAlpha + 2;
        if (gUnitActorFirstStatusIconEntryActive.polygonAlpha >= 0x1f) {
            gUnitActorFirstStatusIconEntryActive.polygonAlpha = 0x1f;
            gUnitActorFirstStatusIconEntryActive.fadeMode = 0;
        }
    }
    if (gUnitActorFirstStatusIconEntryActive.polygonAlpha <= 1) {
        return;
    }
    statusIconEntryIndex = 0;
    goto c1;
b1:
    if (gUnitActorFirstStatusIconEntryActive.entries[statusIconEntryIndex].active != 0) {
        UnitActor_StepStatusIconAnimation(&gUnitActorFirstStatusIconEntryActive.entries[statusIconEntryIndex].animation);
    }
    statusIconEntryIndex++;
c1:
    if (statusIconEntryIndex < 12) {
        goto b1;
    }
    if (gUnitActorFirstStatusIconEntryActive.selectionRebuildRequested) {
        gUnitActorFirstStatusIconEntryActive.selectionRebuildRequested = 0;
        statusIconEntryIndex = 0;
        goto c2;
b2:
        if (gUnitActorFirstStatusIconEntryActive.entries[statusIconEntryIndex].active != 0) {
            UnitActor_RebuildStatusIconSelection((void *)gUnitActorFirstStatusIconEntryActive.entries[statusIconEntryIndex].unitAddress, &gUnitActorFirstStatusIconEntryActive.entries[statusIconEntryIndex].animation, 1);
        }
        statusIconEntryIndex++;
c2:
        if (statusIconEntryIndex < 12) {
            goto b2;
        }
    }
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

#pragma opt_loop_invariants off
#pragma opt_propagation off

#define REG(a) (*(vu32 *)(a))
static inline void TC(s32 textureSFx12, s32 textureTFx12)
{
    REG(0x4000488) = (u32)(u16)(s16)(textureSFx12 >> 8) | ((u32)(u16)(s16)(textureTFx12 >> 8) << 16);
}
static inline void Vtx(s16 x, s16 y, s16 z)
{
    REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16);
    REG(0x400048c) = (u32)(u16)z;
}
static inline void Trans(s32 x, s32 y, s32 z)
{
    REG(0x4000470) = x;
    REG(0x4000470) = y;
    REG(0x4000470) = z;
}
static inline void Scale(s32 x, s32 y, s32 z)
{
    REG(0x400046c) = x;
    REG(0x400046c) = y;
    REG(0x400046c) = z;
}
void UnitActor_DrawStatusIcons(void)
{
    s16 actorRenderPosition[3];
    s16 mapViewX = 0;
    s16 mapViewY = 0;
    UiTextureView *iconTexture;
    u32 textureFormat;
    u32 alternatePaletteAddress;
    u32 textureSFx12;
    u32 textureTFx12;
    u16 halfWidth;
    u32 basePaletteAddress;
    u32 textureWidthSizeCode;
    u32 textureHeightSizeCode;
    u32 textureAddress;
    u32 paletteStrideBytes;
    u8 statusEntryIndex;
    UnitActorStatusIconEntry *statusEntry;
    s32 iconRectIndex;
    UiTextureRect *iconRect;
    u32 iconWidthPixels;
    u32 iconHeightPixels;
    u16 halfHeight;
    iconTexture = UiTexture_FindByName(gUnitActorStatusIconTextureKeyStorage);
    textureFormat = iconTexture->textureFormat;
    textureWidthSizeCode = iconTexture->textureWidthSizeCode;
    textureHeightSizeCode = iconTexture->textureHeightSizeCode;
    textureAddress = iconTexture->textureAddress;
    basePaletteAddress = UiTexture_GetPaletteAddress(iconTexture, 0);
    paletteStrideBytes = iconTexture->paletteByteCount;
    alternatePaletteAddress = UiTexture_GetPaletteAddress(iconTexture, 0);
    alternatePaletteAddress += paletteStrideBytes;
    if (DualScreen3D_IsEnabled() != 0) {
        return;
    }
    if (gUnitActorFirstStatusIconEntryActive.polygonAlpha <= 1) {
        return;
    }
    if (Map_IsInitialized() != 0) {
        Map_GetViewPosition(&mapViewX, &mapViewY);
    }
    REG(0x40004a8) = (textureAddress >> 3) | (textureFormat << 26) | 0x40000000 | (textureWidthSizeCode << 20) | (textureHeightSizeCode << 23) | 0x20000000;
    REG(0x40004a4) = 0x1f0000c0 | (gUnitActorFirstStatusIconEntryActive.polygonAlpha << 16);
    REG(0x4000500) = 1;
    REG(0x4000480) = 0x7fff;
    statusEntryIndex = 0;
    goto cond;
body:
    {
        statusEntry = &gUnitActorFirstStatusIconEntryActive.entries[statusEntryIndex];
        if (statusEntry->active == 0) goto next;
        if (statusEntry->animation.statusFlagBits[0] == 0 && statusEntry->animation.statusFlagBits[1] == 0 && statusEntry->animation.statusFlagBits[2] == 0) goto next;
        iconRectIndex = UnitActor_GetStatusIconIndex(statusEntry->animation.selectedStatusFlag, (void *)statusEntry->unitAddress);
        if (iconRectIndex == -1) goto next;
        if (UnitActor_GetStatusIconPaletteSelector(statusEntry->animation.selectedStatusFlag) == 0) {
            REG(0x40004ac) = basePaletteAddress >> (4 - (textureFormat == 2));
        } else {
            REG(0x40004ac) = alternatePaletteAddress >> (4 - (textureFormat == 2));
        }
        iconRect = UiTexture_GetRect(iconTexture, iconRectIndex);
        iconWidthPixels = iconRect ? iconRect->widthPixels : 0;
        iconHeightPixels = iconRect ? iconRect->heightPixels : 0;
        textureSFx12 = (iconRect ? iconRect->textureX : 0) << 12;
        textureTFx12 = (iconRect ? iconRect->textureY : 0) << 12;
        halfWidth = iconWidthPixels >> 1;
        halfHeight = iconHeightPixels >> 1;
        UnitActor_GetRenderPositionByUnit(statusEntry->unitAddress, actorRenderPosition);
        REG(0x4000444) = 0;
        Trans(actorRenderPosition[0] - mapViewX, actorRenderPosition[1] + statusEntry->animation.iconYOffset - mapViewY - 0x20, -(0xa000 - actorRenderPosition[2] * 10));
        Scale(statusEntry->animation.scaleFx12, statusEntry->animation.scaleFx12, 0x1000);
        TC(textureSFx12, textureTFx12);
        Vtx(-halfWidth, -halfHeight, 0);
        TC(textureSFx12, textureTFx12 + (iconHeightPixels << 12));
        Vtx(-halfWidth, halfHeight, 0);
        TC(textureSFx12 + (iconWidthPixels << 12), textureTFx12 + (iconHeightPixels << 12));
        Vtx(halfWidth, halfHeight, 0);
        TC(textureSFx12 + (iconWidthPixels << 12), textureTFx12);
        Vtx(halfWidth, -halfHeight, 0);
        REG(0x4000448) = 1;
    }
next:
    statusEntryIndex++;
cond:
    if (statusEntryIndex < 12) goto body;
    REG(0x4000504) = 0;
}
#pragma opt_propagation reset
#pragma opt_loop_invariants reset

#pragma opt_lifetimes off
void UnitActor_RebuildStatusIconSelection(void *unit, UnitActorStatusIconAnimation *animation, s32 requireIconMapping)
{
    s32 needsNewSelection;
    s32 flagBitIndex;
    s32 statusFlag;
    s32 flagWordIndex;
    s32 unclampedVisibleFrameCount;
    animation->statusFlagBits[0] = 0;
    animation->statusFlagBits[1] = 0;
    animation->statusFlagBits[2] = 0;
    animation->statusCount = 0;
    needsNewSelection = 1;
    statusFlag = 0;
    goto c1;
b1:
    if (Unit_TestFlagSafe(unit, statusFlag) != 0) {
        flagWordIndex = statusFlag >> 5;
        flagBitIndex = statusFlag & 0x1f;
        if (requireIconMapping != 0) {
            if (UnitActor_GetStatusIconIndex(statusFlag, unit) == -1) {
                goto n1;
            }
        }
        animation->statusFlagBits[flagWordIndex] |= 1u << flagBitIndex;
        animation->statusCount = animation->statusCount + 1;
        if (statusFlag == animation->selectedStatusFlag) {
            needsNewSelection = 0;
        }
    }
n1:
    statusFlag++;
c1:
    if (statusFlag < 0x49) {
        goto b1;
    }
    if (animation->statusCount != 0 && needsNewSelection != 0) {
        statusFlag = 0;
        goto c2;
b2:
        if (animation->statusFlagBits[statusFlag >> 5] & (1u << (statusFlag & 0x1f))) {
            animation->selectedStatusFlag = statusFlag;
            goto out;
        }
        statusFlag++;
c2:
        if (statusFlag < 0x49) {
            goto b2;
        }
    }
out:
    if (animation->statusCount == 0) {
        return;
    }
    unclampedVisibleFrameCount = _s32_div_f(0xb4, animation->statusCount);
    animation->visibleFrameCount = unclampedVisibleFrameCount;
    if (animation->visibleFrameCount < 0x2d) {
        animation->visibleFrameCount = 0x2d;
    } else if (animation->visibleFrameCount > 0x5a) {
        animation->visibleFrameCount = 0x5a;
    }
    animation->hiddenFrameCount = animation->visibleFrameCount >> 2;
}
#pragma opt_lifetimes reset

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 UnitActor_GetSelectedStatusIconOrdinal(UnitActorStatusIconAnimation *animation)
{
    s32 flagWordIndex;
    s32 flagBitIndex;
    u8 ordinal;
    ordinal = 0;
    flagWordIndex = 0;
    goto cw;
bw:
    flagBitIndex = 0;
    goto cb;
bb:
    if (animation->statusFlagBits[flagWordIndex] & (1u << flagBitIndex)) {
        ordinal = (u8)(ordinal + 1);
    }
    if (animation->selectedStatusFlag == flagBitIndex + flagWordIndex * 32) {
        return ordinal;
    }
    flagBitIndex++;
cb:
    if (flagBitIndex < 0x20) {
        goto bb;
    }
    flagWordIndex++;
cw:
    if (flagWordIndex < 3) {
        goto bw;
    }
    return 0;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

BOOL UnitActor_StepStatusIconAnimation(UnitActorStatusIconAnimation *animation)
{
    u32 frame;
    BOOL visible;
    if (animation->statusCount == 0) {
        return 0;
    }
    frame = ++animation->frameCounter;
    if (frame > animation->visibleFrameCount + animation->hiddenFrameCount) {
        animation->frameCounter = 0;
        animation->scaleFx12 = 0;
        UnitActor_SelectNextStatusIcon(&animation->selectedStatusFlag, animation->statusFlagBits);
        visible = 0;
    } else if (frame >= animation->visibleFrameCount) {
        animation->scaleFx12 = 0;
        visible = 0;
    } else {
        if (frame < 8) {
            animation->scaleFx12 = (frame << 12) >> 3;
        } else if (frame <= animation->visibleFrameCount - 8) {
            animation->scaleFx12 = 0x1000;
        } else {
            animation->scaleFx12 = ((animation->visibleFrameCount - frame) << 12) >> 3;
        }
        visible = 1;
    }
    animation->iconYOffset = gFxSinCosTable[((u16)(animation->frameCounter * 2000 + (u32)&animation->frameCounter) >> 4) * 2] >> 11;
    return visible;
}

#pragma opt_strength_reduction off

s32 UnitActor_GetStatusIconIndex(u32 statusFlag, void *unit)
{
    s32 mapRowIndex = 0;
    goto cond;
body:
    if (statusFlag == gUnitActorFirstStatusIconFlag[mapRowIndex].statusFlag) {
        if (statusFlag == 0x15) {
            UnitFlagRecord *statusFlagRecord = SystemData_GetUnitFlagRecord(0x15);
            u8 *statusCounters = Unit_GetBattleSlotProperty(unit, 0x40);
            u32 statusCounter;
            if (statusCounters == 0) {
                return -1;
            }
            statusCounter = statusCounters[statusFlagRecord->counterIndex];
            if (statusCounter <= 1) {
                return (s8)(u8)(gUnitActorFirstStatusIconFlag[mapRowIndex].iconIndex + 2);
            }
            if (statusCounter != 2) {
                return (s8)gUnitActorFirstStatusIconFlag[mapRowIndex].iconIndex;
            }
            return (s8)(u8)(gUnitActorFirstStatusIconFlag[mapRowIndex].iconIndex + 1);
        }
        return (s8)gUnitActorFirstStatusIconFlag[mapRowIndex].iconIndex;
    }
    mapRowIndex++;
cond:
    if (gUnitActorFirstStatusIconFlag[mapRowIndex].statusFlag != 0x49) {
        goto body;
    }
    return -1;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off

u8 UnitActor_GetStatusIconPaletteIndex(u32 iconIndex)
{
    u32 mapRowIndex = 0;
    goto cond;
body:
    if (iconIndex == gUnitActorFirstStatusIconIndex[mapRowIndex * 3]) {
        return gUnitActorStatusIconMappingTailStorage[mapRowIndex * 3];
    }
    mapRowIndex++;
cond:
    if (((u8 *)gUnitActorFirstStatusIconFlag)[mapRowIndex * 3] != 0x49) {
        goto body;
    }
    return 0;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
static inline BOOL chk(u32 d)
{
    return (Unit_GetProperty(d, 8) & 0x20) != 0;
}
BOOL UnitActor_AddStatusIconEntry(u32 unitAddress)
{
    u8 statusIconEntryIndex;
    if (chk(unitAddress)) {
        return 0;
    }
    statusIconEntryIndex = 0;
    goto cond;
body:
    if (((u8 *)&gUnitActorFirstStatusIconEntryActive)[statusIconEntryIndex * 0x24] == 0) {
        u8 *statusEntries;
        u32 entryOffset;
        Battle_GetContext();
        entryOffset = statusIconEntryIndex * 0x24;
        statusEntries = ((u8 *)&gUnitActorFirstStatusIconEntryActive);
        MI_CpuFill8(statusEntries + entryOffset, 0, 0x24);
        *(u32 *)(gUnitActorFirstStatusIconUnit + entryOffset) = unitAddress;
        statusEntries[entryOffset] = 1;
        return 1;
    }
    statusIconEntryIndex++;
cond:
    if (statusIconEntryIndex < 0xc) {
        goto body;
    }
    return 0;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
BOOL UnitActor_RemoveStatusIconEntryByUnit(u32 unitAddress)
{
    u32 statusIconEntryIndex;
    u32 *storedUnitAddress;
    if (chk(unitAddress)) {
        return 0;
    }
    statusIconEntryIndex = 0;
    goto cond;
body:
    if (((u8 *)&gUnitActorFirstStatusIconEntryActive)[statusIconEntryIndex * 0x24] == 1 && (storedUnitAddress = (u32 *)(gUnitActorFirstStatusIconUnit + statusIconEntryIndex * 0x24), *storedUnitAddress == unitAddress)) {
        MI_CpuFill8(((u8 *)&gUnitActorFirstStatusIconEntryActive) + statusIconEntryIndex * 0x24, 0, 0x24);
        return 1;
    }
    statusIconEntryIndex++;
cond:
    if (statusIconEntryIndex < 0xc) {
        goto body;
    }
    return 0;
}
#pragma opt_strength_reduction reset

void UnitActor_RequestStatusIconFadeOut(void)
{
    gUnitActorFirstStatusIconEntryActive.fadeMode = 1;
}

void UnitActor_RequestStatusIconFadeIn(void)
{
    gUnitActorFirstStatusIconEntryActive.fadeMode = 2;
}

BOOL UnitActor_IsStatusIconFadeComplete(void)
{
    u32 fadeMode = gUnitActorFirstStatusIconEntryActive.fadeMode;
    if (fadeMode == 1) {
        return gUnitActorFirstStatusIconEntryActive.polygonAlpha == 1;
    }
    return fadeMode != 2;
}

void UnitActor_RequestStatusIconSelectionRebuild(void)
{
    gUnitActorFirstStatusIconEntryActive.selectionRebuildRequested = 1;
}

typedef struct KeyedVisualCurveRecord {
    s32 *keyframeData;
    u32 field04;
    u32 field08;
    u8 keyframeCount;
    u8 pad0d[3];
} KeyedVisualCurveRecord;

typedef struct KeyedVisualStateView {
    struct KeyedVisualStateView *previous;
    struct KeyedVisualStateView *next;
    void *task;
    u32 keyOrPackedPosition;
    s32 visualVariantIndex;
    s32 phaseTick;
    s32 phaseIndex;
    KeyedVisualCurveRecord scalePhaseCurves[3];
    KeyedVisualCurveRecord xOffsetPhaseCurves[3];
    KeyedVisualCurveRecord yOffsetPhaseCurves[3];
    s32 scaleFx12;
    s32 xOffsetFx12;
    s32 yOffsetFx12;
    u8 packedPositionMode : 1;
    u8 phaseCurvesLoaded : 1;
    u8 removalRequested : 1;
} KeyedVisualStateView;

typedef struct KeyedVisualTaskContextPrefixView {
    u32 field00;
    u32 field04;
    KeyedVisualStateView *visualState;
    void (*yieldCallback)(s32);
} KeyedVisualTaskContextPrefixView;

typedef struct KeyedVisualPaletteColorBytes { u8 b, g, r; } KeyedVisualPaletteColorBytes;

extern s32 Curve_EvaluateChannel(void *channel, u32 tick);
extern void *Mem_AllocSigned(s32 heapId, s32 signedSize);
extern char gMenuGraphicsKeyedVisualArchivePathStorage[];
extern char gMenuGraphicsKeyedVisualPaletteTextureKeyStorage[];
extern char gMenuGraphicsKeyedVisualDrawTextureKeyStorage[];
extern char gMenuGraphicsPairedKeyVisualDrawTextureKeyStorage[];
extern FileEntrySlot *FileEntry_OpenPacked(void *, void *, s32, s32);
extern void FileEntry_StartRead(FileEntrySlot *, void *, u32);
extern s32 FileEntry_IsDone(FileEntrySlot *);
extern void Mem_FreeThunk(void *);
extern s32 Graphics_HasScenePaletteTransform(void);
extern void TransferQueue_Push(s32, void *, u32, u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, void *);
extern s32 Color_CalculateLumaFx32(s32, s32, s32);
extern void Color_ConvertLumaChromaToBgr555(s32, s32, s32, u8 *, u8 *, u8 *);
extern void GraphicsTransfer_QueuePaletteBuffer(void *, u32, u32, s32);
extern void DList_RemoveAndFree(KeyedVisualStateView *, void *);
extern KeyedVisualTaskContextPrefixView *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);
extern void DList_Append(void *n, void *d);
extern u8 gMenuGraphicsKeyedVisualAvailabilityTextureKeyStorage;
extern u8 gMenuGraphicsPairedKeyVisualAvailabilityTextureKeyStorage;
extern void Task_Pause(void *task);
extern void Task_Resume(void *task);

void MenuGraphics_ClearKeyedVisualState(KeyedVisualStateView *visualState)
{
    MI_CpuFill8(visualState, 0, sizeof(*visualState));
}

static inline u32 last(KeyedVisualCurveRecord *p, u32 i)
{
    KeyedVisualCurveRecord *e = &p[i];
    return e->keyframeData[(e->keyframeCount - 1) * 2];
}

s32 MenuGraphics_AreKeyedVisualPhaseCurvesComplete(KeyedVisualStateView *visualState)
{
    u32 phaseTick = visualState->phaseTick;
    if (last(visualState->scalePhaseCurves, visualState->phaseIndex) > phaseTick) return 0;
    if (last(visualState->xOffsetPhaseCurves, visualState->phaseIndex) > phaseTick) return 0;
    return last(visualState->yOffsetPhaseCurves, visualState->phaseIndex) <= phaseTick;
}

void MenuGraphics_StepKeyedVisualCurves(KeyedVisualStateView *visualState)
{
    visualState->scaleFx12 = Curve_EvaluateChannel(&visualState->scalePhaseCurves[visualState->phaseIndex], (u32)visualState->phaseTick);
    visualState->xOffsetFx12 = Curve_EvaluateChannel(&visualState->xOffsetPhaseCurves[visualState->phaseIndex], (u32)visualState->phaseTick);
    visualState->yOffsetFx12 = Curve_EvaluateChannel(&visualState->yOffsetPhaseCurves[visualState->phaseIndex], (u32)visualState->phaseTick);
    visualState->phaseTick += 2;
    if (visualState->phaseIndex != 1) return;
    if (MenuGraphics_AreKeyedVisualPhaseCurvesComplete(visualState) != 0) visualState->phaseTick = 0;
}

#pragma opt_propagation off
#pragma opt_strength_reduction off

s32 *MenuGraphics_ReadKeyedVisualCurve(s32 *source, KeyedVisualCurveRecord *curveOut)
{
    s32 keyframeIndex;
    s32 tickWordIndex;
    s32 valueWordIndex;
    s32 keyframeValue;
    s32 *keyframeData;
    u8 keyframeCount = *(u8 *)source;
    source = (s32 *)((u8 *)source + 4);
    curveOut->keyframeCount = keyframeCount;
    curveOut->keyframeData = Mem_AllocSigned(3, keyframeCount * 8);
    keyframeIndex = 0;
    goto cond;
body:
    tickWordIndex = keyframeIndex * 2;
    curveOut->keyframeData[tickWordIndex] = source[0] >> 12;
    keyframeValue = source[1];
    keyframeData = curveOut->keyframeData;
    valueWordIndex = tickWordIndex + 1;
    keyframeData[valueWordIndex] = keyframeValue;
    source += 2;
    keyframeIndex++;
cond:
    if (keyframeIndex < curveOut->keyframeCount) goto body;
    return source;
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset

void MenuGraphics_ReadKeyedVisualPhaseCurves(s32 *source, KeyedVisualStateView *visualState, s32 phaseIndex)
{
    source = MenuGraphics_ReadKeyedVisualCurve(source, &visualState->scalePhaseCurves[phaseIndex]);
    source = MenuGraphics_ReadKeyedVisualCurve(source, &visualState->xOffsetPhaseCurves[phaseIndex]);
    MenuGraphics_ReadKeyedVisualCurve(source, &visualState->yOffsetPhaseCurves[phaseIndex]);
}

void MenuGraphics_RequestKeyedVisualRemoval(KeyedVisualStateView *visualState)
{
    visualState->removalRequested = 1;
}

#pragma opt_propagation off
#pragma opt_lifetimes off

static inline u32 pk(s32 v)
{
    return (u16)(((v << 8) >> 16));
}


void MenuGraphics_RunKeyedVisualTask(KeyedVisualTaskContextPrefixView *taskContext)
{
    FileEntrySlot *curveFileHandles[3];
    u32 curveFileByteCounts[3];
    void *curveFileBuffers[3];
    struct { KeyedVisualPaletteColorBytes paletteColor; s16 mapViewY; s16 mapViewX; s16 renderPosition[4]; } drawWorkspace;
    s32 i;
    s32 noPendingReads;
    s32 red, green, blue;
    u32 curveFileByteCount;
    FileEntrySlot *fileHandle;
    void *p;
    u32 textureWidthCode;
    u16 halfRectWidth;
    u16 halfRectHeight;
    u32 paletteAddress;
    u32 paletteByteCount;
    u16 *paletteBuffer;
    void *curveFileBuffer;

    void *animationArchiveIndexData = gMenuGraphicsIconAnimationIndexStorage.archiveIndex;
    char *animationArchivePath = gMenuGraphicsKeyedVisualArchivePathStorage;
    switch (taskContext->visualState->visualVariantIndex) {
    case 0:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 0, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 1, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 2, 1);
        break;
    case 1:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 3, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 4, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 5, 1);
        break;
    case 2:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 6, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 7, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 8, 1);
        break;
    case 3:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 9, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 10, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 11, 1);
        break;
    case 4:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 12, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 13, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 14, 1);
        break;
    case 5:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 15, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 16, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 17, 1);
        break;
    }
    i = 0;
    goto c1;
b1:
    fileHandle = curveFileHandles[i];
    curveFileByteCount = curveFileByteCounts[i] = FileEntry_GetSize(fileHandle);
    curveFileBuffers[i] = Mem_AllocSigned(5, curveFileByteCount);
    FileEntry_StartRead(fileHandle, curveFileBuffers[i], curveFileByteCount);
    i++;
c1:
    if (i < 3) goto b1;
w0:
    noPendingReads = 1;
    i = 0;
    goto c2;
b2:
    fileHandle = curveFileHandles[i];
    if (fileHandle != 0) {
        if (FileEntry_IsDone(fileHandle) == 0) {
            noPendingReads = 0;
            goto n2;
        }
    }
    if (fileHandle != 0) {
        FileEntry_Close(fileHandle);
        curveFileHandles[i] = 0;
    }
n2:
    i++;
c2:
    if (i < 3) goto b2;
    if (noPendingReads == 0) {
        taskContext->yieldCallback(1);
        goto w0;
    }
    i = 0;
    goto c3;
b3:
    if (curveFileHandles[i] != 0) FileEntry_Close(curveFileHandles[i]);
    curveFileBuffer = curveFileBuffers[i];
    MenuGraphics_ReadKeyedVisualPhaseCurves((s32 *)curveFileBuffer, taskContext->visualState, i);
    Mem_FreeThunk(curveFileBuffer);
    i++;
c3:
    if (i < 3) goto b3;
    taskContext->visualState->phaseCurvesLoaded = 1;
    if (Graphics_HasScenePaletteTransform() != 0 && taskContext->visualState->packedPositionMode == 0) {
        UiTextureView *paletteTexture = UiTexture_FindByName(gMenuGraphicsKeyedVisualPaletteTextureKeyStorage);
        paletteAddress = UiTexture_GetPaletteAddress(paletteTexture, 0);
        paletteByteCount = *(u16 *)((u8 *)paletteTexture + 0x12);
        paletteBuffer = Mem_AllocSigned(5, paletteByteCount);
        TransferQueue_Push(0x24, paletteBuffer, paletteAddress + 0x6894000, paletteByteCount);
        goto cw;
    bw:
        taskContext->yieldCallback(1);
    cw:
        if (GraphicsTransferQueue_ContainsTransfer(paletteAddress + 0x6894000, paletteBuffer) != 0) goto bw;
        i = 0;
        goto c4;
    b4:
        red = ((volatile u16 *)paletteBuffer)[i] & 0x1f;
        drawWorkspace.paletteColor.r = red;
        green = ((((volatile u16 *)paletteBuffer)[i] & 0x3e0) >> 5) & 0xff;
        drawWorkspace.paletteColor.g = green;
        blue = ((((volatile u16 *)paletteBuffer)[i] & 0x7c00) >> 10) & 0xff;
        drawWorkspace.paletteColor.b = blue;
        Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(red, green, blue), -0x2d2b, 0x1bbb, &drawWorkspace.paletteColor.r, &drawWorkspace.paletteColor.g, &drawWorkspace.paletteColor.b);
        paletteBuffer[i] = drawWorkspace.paletteColor.r | (drawWorkspace.paletteColor.g << 5) | (drawWorkspace.paletteColor.b << 10);
        i++;
    c4:
        if (i < (paletteByteCount >> 1)) goto b4;
        GraphicsTransfer_QueuePaletteBuffer(paletteBuffer, paletteAddress, paletteByteCount, 1);
    }
    goto cl;
bl:
    {
        UiTextureRect *textureRect;
        s32 drawDepth;
        drawWorkspace.mapViewX = 0;
        drawWorkspace.mapViewY = 0;
        {
            u32 textureFormat;
            u32 textureHeightCode;
            u32 textureAddress;
            UiTextureView *drawTexture;
            u32 drawPaletteAddress;
            if (taskContext->visualState->packedPositionMode == 0) drawTexture = UiTexture_FindByName(gMenuGraphicsKeyedVisualDrawTextureKeyStorage);
            else drawTexture = UiTexture_FindByName(gMenuGraphicsPairedKeyVisualDrawTextureKeyStorage);
            textureWidthCode = drawTexture->textureWidthSizeCode;
            textureFormat = drawTexture->textureFormat;
            textureHeightCode = drawTexture->textureHeightSizeCode;
            textureAddress = drawTexture->textureAddress;
            drawPaletteAddress = UiTexture_GetPaletteAddress(drawTexture, 0);
            MenuGraphics_StepKeyedVisualCurves(taskContext->visualState);
            if (taskContext->visualState->packedPositionMode == 0) {
                if (Map_IsInitialized() != 0) Map_GetViewPosition(&drawWorkspace.mapViewX, &drawWorkspace.mapViewY);
            }
            *(vu32 *)0x40004a8 = (textureAddress >> 3) | (textureFormat << 26) | 0x40000000 | (textureWidthCode << 20) | (textureHeightCode << 23) | 0x20000000;
            *(vu32 *)0x40004a4 = 0x1f1f00c0;
            *(vu32 *)0x4000480 = 0x7fff;
            *(vu32 *)0x4000500 = 1;
            *(vu32 *)0x40004ac = drawPaletteAddress >> (4 - (textureFormat == 2));
            if (taskContext->visualState->packedPositionMode == 0) textureRect = UiTexture_GetRect(drawTexture, taskContext->visualState->visualVariantIndex);
            else textureRect = UiTexture_GetRect(drawTexture, taskContext->visualState->visualVariantIndex - 3);
        }
        {
            u32 textureUStartFx12;
            u32 rectWidth;
            u32 rectHeight;
            u32 textureVStartFx12;
            s32 uniformScaleFx12;
            rectWidth = textureRect ? textureRect->widthPixels : 0;
            rectHeight = textureRect ? textureRect->heightPixels : 0;
            textureUStartFx12 = (textureRect ? textureRect->textureX : 0) << 12;
            textureVStartFx12 = (textureRect ? textureRect->textureY : 0) << 12;
            halfRectWidth = rectWidth >> 1;
            halfRectHeight = rectHeight >> 1;
            if (taskContext->visualState->packedPositionMode == 0) {
                UnitActor_GetRenderPositionByUnit(taskContext->visualState->keyOrPackedPosition, drawWorkspace.renderPosition);
                drawDepth = -0xa000;
            } else {
                u32 packedPosition = taskContext->visualState->keyOrPackedPosition;
                drawDepth = 0;
                drawWorkspace.renderPosition[1] = packedPosition;
                drawWorkspace.renderPosition[0] = (packedPosition & 0xffff0000) >> 16;
            }
            REG(0x4000444) = 0;
            Trans(drawWorkspace.renderPosition[0] - drawWorkspace.mapViewX + (taskContext->visualState->xOffsetFx12 >> 12), drawWorkspace.renderPosition[1] - drawWorkspace.mapViewY - (taskContext->visualState->yOffsetFx12 >> 12), drawDepth);
            uniformScaleFx12 = taskContext->visualState->scaleFx12; Scale(uniformScaleFx12, uniformScaleFx12, 0x1000);
            TC(textureUStartFx12, textureVStartFx12);
            Vtx(-halfRectWidth, -halfRectHeight, 0);
            TC(textureUStartFx12, textureVStartFx12 + (rectHeight << 12));
            Vtx(-halfRectWidth, halfRectHeight, 0);
            TC(textureUStartFx12 + (rectWidth << 12), textureVStartFx12 + (rectHeight << 12));
            Vtx(halfRectWidth, halfRectHeight, 0);
            TC(textureUStartFx12 + (rectWidth << 12), textureVStartFx12);
            Vtx(halfRectWidth, -halfRectHeight, 0);
            *(vu32 *)0x4000448 = 1;
            *(vu32 *)0x4000504 = 0;
        }
        taskContext->yieldCallback(1);
    }
cl:
    if (taskContext->visualState->removalRequested == 0) goto bl;
    i = 0;
    goto c5;
b5:
    if (taskContext->visualState->scalePhaseCurves[i].keyframeData != 0) Mem_FreeThunk((void *)taskContext->visualState->scalePhaseCurves[i].keyframeData);
    if (taskContext->visualState->xOffsetPhaseCurves[i].keyframeData != 0) Mem_FreeThunk((void *)taskContext->visualState->xOffsetPhaseCurves[i].keyframeData);
    if (taskContext->visualState->yOffsetPhaseCurves[i].keyframeData != 0) Mem_FreeThunk((void *)taskContext->visualState->yOffsetPhaseCurves[i].keyframeData);
    i++;
c5:
    if (i < 3) goto b5;
    DList_RemoveAndFree(taskContext->visualState, &gMenuGraphicsKeyedVisualListHead);
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset

void MenuGraphics_CreateKeyedVisualTask(u32 unitAddress, u32 positionX, u32 positionY, u32 visualVariantIndex)
{
    KeyedVisualStateView *visualState;
    visualState = Mem_AllocSigned(3, 0xbc);
    MenuGraphics_ClearKeyedVisualState(visualState);
    visualState->task = Task_Create(3, (u32)MenuGraphics_RunKeyedVisualTask, 0x1000, 0xb9);
    ((KeyedVisualTaskContextPrefixView *)visualState->task)->visualState = visualState;
    visualState->visualVariantIndex = visualVariantIndex;
    if (unitAddress != 0) {
        visualState->keyOrPackedPosition = unitAddress;
        visualState->packedPositionMode = 0;
    } else {
        visualState->keyOrPackedPosition = positionY | (positionX << 16);
        visualState->packedPositionMode = 1;
    }
    DList_Append(visualState, &gMenuGraphicsKeyedVisualListHead);
}

void MenuGraphics_EnsureKeyedVisualTask(u32 unitAddress, u32 visualVariantIndex)
{
    KeyedVisualStateView *visualState;
    if (UiTexture_FindByName(&gMenuGraphicsKeyedVisualAvailabilityTextureKeyStorage) == 0) return;
    visualState = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (visualState->keyOrPackedPosition == unitAddress) return;
    visualState = visualState->next;
cond:
    if (visualState != 0) goto body;
    MenuGraphics_CreateKeyedVisualTask(unitAddress, 0, 0, visualVariantIndex);
}

u32 MenuGraphics_CreatePairedKeyVisualTask(u32 positionX, u32 positionY, u32 visualVariantIndex)
{
    KeyedVisualStateView *visualState;
    u32 packedPosition = positionY | (positionX << 16);
    if (UiTexture_FindByName(&gMenuGraphicsPairedKeyVisualAvailabilityTextureKeyStorage) == 0) return 0;
    visualState = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (visualState->keyOrPackedPosition == packedPosition) {
        MenuGraphics_RequestKeyedVisualRemoval(visualState);
        goto done;
    }
    visualState = visualState->next;
cond:
    if (visualState != 0) goto body;
done:
    MenuGraphics_CreateKeyedVisualTask(0, positionX, positionY, visualVariantIndex);
    return packedPosition;
}

BOOL MenuGraphics_PollKeyedVisualPhaseComplete(u32 visualKey)
{
    KeyedVisualStateView *visualState = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (visualKey == visualState->keyOrPackedPosition) {
        if (visualState->phaseCurvesLoaded == 0) return 0;
        if (MenuGraphics_AreKeyedVisualPhaseCurvesComplete(visualState) != 0) {
        switch (visualState->phaseIndex) {
        case 0:
            visualState->phaseIndex = 1;
            visualState->phaseTick = 0;
            break;
        case 1:
            break;
        case 2:
            MenuGraphics_RequestKeyedVisualRemoval(visualState);
            break;
        default:
            break;
        }
        return 1;
        }
        return 0;
    }
    visualState = visualState->next;
cond:
    if (visualState != 0) goto body;
    return 1;
}

BOOL MenuGraphics_StartKeyedVisualExitPhase(u32 visualKey)
{
    KeyedVisualStateView *visualState = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (visualKey == visualState->keyOrPackedPosition) {
        visualState->phaseIndex = 2;
        visualState->phaseTick = 0;
        return 1;
    }
    visualState = visualState->next;
cond:
    if (visualState != 0) goto body;
    return 0;
}

BOOL MenuGraphics_RequestKeyedVisualRemovalByKey(u32 visualKey)
{
    KeyedVisualStateView *visualState = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (visualKey == visualState->keyOrPackedPosition) {
        MenuGraphics_RequestKeyedVisualRemoval(visualState);
        return 1;
    }
    visualState = visualState->next;
cond:
    if (visualState != 0) goto body;
    return 0;
}

void MenuGraphics_SetKeyedVisualTasksPaused(s32 paused)
{
    KeyedVisualStateView *visualState = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (paused != 0 && visualState->task != 0) {
        Task_Pause(visualState->task);
    } else if (paused == 0 && visualState->task != 0) {
        Task_Resume(visualState->task);
    }
    visualState = visualState->next;
cond:
    if (visualState != 0) goto body;
}
#undef REG

// linker-alias: gUnitActorFirstStatusIconIndex gUnitActorFirstStatusIconFlag 1 .data
// linker-alias: gUnitActorStatusIconMappingTailStorage gUnitActorFirstStatusIconFlag 2 .data
UnitActorStatusIconMapEntry gUnitActorFirstStatusIconFlag[24] = {
    {0x05, 0x00, 0},
    {0x06, 0x01, 0},
    {0x07, 0x02, 0},
    {0x08, 0x03, 0},
    {0x0d, 0x04, 0},
    {0x14, 0x05, 0},
    {0x15, 0x06, 0},
    {0x19, 0x09, 0},
    {0x1a, 0x0a, 0},
    {0x1b, 0x0b, 0},
    {0x1c, 0x0c, 0},
    {0x1f, 0x0d, 1},
    {0x20, 0x0e, 1},
    {0x21, 0x0f, 1},
    {0x2e, 0x10, 0},
    {0x31, 0x11, 0},
    {0x32, 0x11, 0},
    {0x33, 0x11, 0},
    {0x34, 0x11, 0},
    {0x38, 0x12, 1},
    {0x3b, 0x13, 0},
    {0x47, 0x14, 0},
    {0x0a, 0x15, 1},
    {0x49, 0x16, 0},
};

/* The compiler lays out .bss in reverse definition order. */
// linker-alias: gUnitActorFirstStatusIconEntryBeforeUnitPointer gUnitActorFirstStatusIconEntryActive 0x1 .bss
// linker-alias: gUnitActorFirstStatusIconUnit gUnitActorFirstStatusIconEntryActive 0x4 .bss
// linker-alias: gUnitActorFirstStatusIconAnimationState gUnitActorFirstStatusIconEntryActive 0x8 .bss
// linker-alias: gUnitActorStatusIconEntriesAfterFirst gUnitActorFirstStatusIconEntryActive 0x24 .bss
// linker-alias: gUnitActorStatusIconFadeMode gUnitActorFirstStatusIconEntryActive 0x1b0 .bss
// linker-alias: gUnitActorStatusIconAlpha gUnitActorFirstStatusIconEntryActive 0x1b1 .bss
// linker-alias: gUnitActorStatusIconSelectionRebuildFlags gUnitActorFirstStatusIconEntryActive 0x1b2 .bss
// linker-alias: gUnitActorStatusIconStateResetTail gUnitActorFirstStatusIconEntryActive 0x1b3 .bss
UnitActorStatusIconState gUnitActorFirstStatusIconEntryActive;
// linker-alias: gMenuGraphicsKeyedVisualListHead gMenuGraphicsIconAnimationIndexStorage 0x8 .bss
MenuGraphicsKeyedVisualStorage gMenuGraphicsIconAnimationIndexStorage;
