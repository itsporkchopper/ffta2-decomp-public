#include "types.h"
typedef struct { u32 unit; s16 x; s16 y; s16 yVelocity; s16 targetX; s16 xStep; u8 pad[2]; u8 statusIconState[0x1c]; u8 affineIndex; u8 alternateSpriteVariant : 1; u8 pad2[2]; } MenuGraphicsUnitStripSlotView;
typedef struct {
    MenuGraphicsUnitStripSlotView stripSlots[9];
    s32 stripState; u32 pad0; s32 primaryScaleFx12; s32 primaryScaleStepFx12; s32 secondaryScaleFx12; s32 secondaryScaleStepFx12; u8 transitionPending; u8 transitionUnitCount;
    u8 p1[0x6bc - 0x1ca];
    s32 centerScaleUpdateEnabled; u8 selectedOrderPosition; u8 lastDigitOrderPosition; u8 p2[0x6d5 - 0x6c2]; u8 displayRestoreDelayCount;
    u8 p3[0x76d - 0x6d6]; u8 unitPreviewPresentationEnabled;
    u8 p4[0x860 - 0x76e]; s32 previewTaskHandle;
    u32 fb0 : 1; u32 statusDisplayEnabled : 1; u32 unitDetailsEnabled : 1; u32 fb3 : 1; u32 fb4 : 1; u32 fb5 : 1; u32 fb6 : 1; u32 fb7 : 1;
    u32 fb8 : 1; u32 stripSpriteGroupsAbsent : 1; u32 fb10 : 1; u32 fb11 : 1;
} MenuGraphicsUnitStripTransitionStateView;
typedef struct { u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 f3 : 1; u8 f4 : 1; } MenuGraphicsTransitionUnitRawFlags;
typedef struct { u8 transitionPending; u8 transitionUnitCount; u8 p[2]; u32 transitionUnits[12]; u32 replacementUnits[9]; MenuGraphicsTransitionUnitRawFlags unitFlags[16]; } MenuGraphicsUnitListTransitionView;
typedef struct { u8 pad[0x2e0]; u32 unitKey; u32 fileHandle; u32 readByteCount; u32 readBuffer; u8 cachedPaletteEffectMode; u8 cachedPaletteIntensity; u8 resourceFlags; u8 b2f3; } MenuGraphicsUnitResourceBufferEntryView;
typedef struct { u32 fileHandle; u32 readBuffer; } MenuGraphicsRetiredResourceRead;
typedef struct { u8 pad[0x90]; MenuGraphicsUnitResourceBufferEntryView unitResourceEntries[0x18]; u8 p1[0x2dc + 0x5400 - 0x90 - 0x18 * 0x2f4]; MenuGraphicsRetiredResourceRead retiredReads[0x18]; } MenuGraphicsUnitResourceStateView;
extern MenuGraphicsUnitResourceStateView *gMenuGraphicsUnitResourceState;
extern MenuGraphicsUnitStripTransitionStateView (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix);
extern u32 (gMenuGraphicsUnitListTransitionPayload[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftActive[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftMode[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftUnits[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftStepCount[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftStepIndex[]);
extern s16 (gMenuGraphicsUnitStripFirstSlotX[]);
extern struct { u8 pad[0x10]; s32 mirroredPreviewSequenceComplete; s32 subDisplayState; u8 pad2[0x58 - 0x18]; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern s32 MenuGraphics_PollCachedUnitResourceLoads(void);
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern void Mem_FreeThunk(u32);
extern void Sound_PlayMenuEffect(s32);
extern void MenuGraphics_ShiftUnitStripEntries(u32, void *, s32);
extern void MenuGraphics_UpdateUnitAnimationAndPalettes(void);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
extern void MenuGraphics_RefreshUnitStripFlagBits(void);
extern void MenuGraphics_ClearStatusTextObject(void);
extern void MenuGraphics_ResetStatusTextCache(s32);
extern u32 MenuGraphics_FindUnitResourceSlot(u32);
extern u32 MenuGraphics_FindUnitResourceBufferIndex(u32);
extern void MenuGraphics_ResetUnitResourceSlot(u32);
extern s32 Array_ContainsPointer(u32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(u32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern u32 Unit_GetProperty(u32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, u32);
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_ReleaseStateWhenReadsComplete(void);
extern void MenuGraphics_InitializeState(void);
extern void MenuGraphics_AppendUnitPreview(u32, s32);
extern s32 Task_Create(s32, void *, s32, s32);
extern void MenuGraphics_RunMirroredUnitPreviewSequence(void);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void MenuGraphics_UpdateUnitStripState(void)
{
    //DECL
    s32 resumeIdleState;
    s32 exitMovementComplete;
    u32 h;
    MenuGraphicsUnitResourceBufferEntryView *unitResourceEntry;
    u8 allExitingSlotsReachedThreshold;
    u32 k;
    MenuGraphicsUnitListTransitionView *transitionContext;
    MenuGraphicsRetiredResourceRead *retiredRead;
    u8 transitionUnitSkipCount;
    s32 transitionUnitIndex;
    s32 horizontalStep;
    s32 entryIndex;
    s32 scanIndex;
    s32 exitSlotIndex;
    s32 isFirstPreviewRequest;
    u32 centerUnit;
    MenuGraphicsUnitListTransitionView *previewTransitionContext;
    u8 previewRequested;
    MenuGraphicsUnitStripSlotView *stripSlot;
//ENDDECL
    if (MenuGraphics_PollCachedUnitResourceLoads() == 0) return;
    entryIndex = 0;
    goto cq;
bq:
    retiredRead = &gMenuGraphicsUnitResourceState->retiredReads[entryIndex];
    if (retiredRead->fileHandle != 0) {
        if (FileEntry_IsDone(retiredRead->fileHandle) != 0) {
            FileEntry_Close(retiredRead->fileHandle);
            retiredRead->fileHandle = 0;
            if (retiredRead->readBuffer != 0) {
                Mem_FreeThunk(retiredRead->readBuffer);
                retiredRead->readBuffer = 0;
            }
        }
    }
    entryIndex++;
cq:
    if (entryIndex < 0x18) goto bq;
    switch (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState) {
    case 0:
        return;
    case 1:
    L1:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.transitionPending != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 3;
            centerUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[4].unit;
            scanIndex = 0;
            goto c1;
b1:
            if (centerUnit != gMenuGraphicsUnitListTransitionPayload[scanIndex]) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.centerScaleUpdateEnabled = 0;
                goto L3;
            }
            scanIndex++;
c1:
            if (scanIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.transitionUnitCount) goto b1;
            centerUnit = 0;
            goto L3;
        }
        entryIndex = 0;
        goto c1b;
b1b:
        if (gMenuGraphicsFirstQueuedUnitStripShiftActive[entryIndex * 0x30] != 0) {
            s32 shiftStepIndex;
            u8 shiftStepCount = gMenuGraphicsFirstQueuedUnitStripShiftStepCount[entryIndex * 0x30];
            s32 shiftWeight;
            u32 shiftWeightFx12;
            shiftStepIndex = gMenuGraphicsFirstQueuedUnitStripShiftStepIndex[entryIndex * 0x30];
            if (shiftStepIndex < shiftStepCount / 2) shiftWeight = shiftStepIndex + 1; else shiftWeight = shiftStepCount - shiftStepIndex;
            if (shiftStepIndex == shiftStepCount - 1) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.centerScaleUpdateEnabled = 1;
                shiftWeightFx12 = (u32)shiftWeight << 12;
            } else {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.centerScaleUpdateEnabled = 0;
                shiftWeightFx12 = (u32)shiftWeight << 12;
            }
            MenuGraphics_ShiftUnitStripEntries(*(u32 *)(gMenuGraphicsFirstQueuedUnitStripShiftMode + (u32)entryIndex * 0x30), gMenuGraphicsFirstQueuedUnitStripShiftUnits + (u32)entryIndex * 0x30, (s32)shiftWeightFx12);
            gMenuGraphicsFirstQueuedUnitStripShiftActive[entryIndex * 0x30] = 0;
            goto L2;
        }
        entryIndex++;
c1b:
        if (entryIndex < 0x18) goto b1b;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.displayRestoreDelayCount != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.displayRestoreDelayCount--;
        } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fb7 == 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusDisplayEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitDetailsEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fb0 = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fb3 = 1;
        }
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 = 0x2000;
        MenuGraphics_UpdateUnitAnimationAndPalettes();
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fb11 = 0;
        return;
    case 2:
    L2:
        resumeIdleState = 1;
        entryIndex = 0;
        goto c2;
b2:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[entryIndex];
        horizontalStep = stripSlot->xStep;
        if (horizontalStep == 0) {
            if (entryIndex == 4 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.centerScaleUpdateEnabled != 0) {
                resumeIdleState = 0;
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 += (u32)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12;
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 >= 0x2000 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 >= 0) {
                    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 != 0) Sound_PlayMenuEffect(8);
                    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 = 0x2000;
                    resumeIdleState = 1;
                    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = 0;
                }
            }
        } else {
            resumeIdleState = 0;
            if ((s32)((u32)(stripSlot->x + horizontalStep - stripSlot->targetX) * (u32)(stripSlot->x - stripSlot->targetX)) <= 0) {
                stripSlot->x = stripSlot->targetX;
                stripSlot->xStep = 0;
            } else {
                stripSlot->x += horizontalStep;
            }
        }
        entryIndex++;
c2:
        if (entryIndex < 9) goto b2;
        if (resumeIdleState != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.centerScaleUpdateEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 1;
            MenuGraphics_EnableUnitAnimationAdvance();
            MenuGraphics_RefreshUnitStripFlagBits();
            goto L1;
        }
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fb11 = 1;
        return;
    case 3:
    L3:
        transitionContext = (MenuGraphicsUnitListTransitionView *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.transitionPending;
        allExitingSlotsReachedThreshold = 1;
        transitionUnitIndex = 0;
        goto c3;
b3:
        h = transitionContext->transitionUnits[transitionUnitIndex];
        scanIndex = 0;
        goto c3b;
b3b:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[scanIndex];
        if (stripSlot->unit == h) {
            stripSlot->y += stripSlot->yVelocity;
            stripSlot->yVelocity += 1;
            if (stripSlot->y < 0xe8) allExitingSlotsReachedThreshold = 0;
        }
        scanIndex++;
c3b:
        if (scanIndex < 9) goto b3b;
        if (h == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[4].unit) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusDisplayEnabled = 0;
            MenuGraphics_ClearStatusTextObject();
            MenuGraphics_ResetStatusTextCache(0);
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitDetailsEnabled = 0;
        }
        transitionUnitIndex++;
c3:
        if (transitionUnitIndex < transitionContext->transitionUnitCount) goto b3;
        if (allExitingSlotsReachedThreshold == 0) return;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitPreviewPresentationEnabled == 1) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 5;
            goto L5;
        }
    L3b:
        scanIndex = 0;
        goto c3c;
b3c:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[scanIndex];
        stripSlot->y = 0xb8;
        stripSlot->yVelocity = 0;
        scanIndex++;
c3c:
        if (scanIndex < 9) goto b3c;
        transitionContext = (MenuGraphicsUnitListTransitionView *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.transitionPending;
        scanIndex = 0;
        goto c3d;
b3d:
        h = transitionContext->transitionUnits[scanIndex];
        k = MenuGraphics_FindUnitResourceSlot(h);
        unitResourceEntry = &gMenuGraphicsUnitResourceState->unitResourceEntries[MenuGraphics_FindUnitResourceBufferIndex(h)];
        if (transitionContext->unitFlags[scanIndex].f0 == 1 || transitionContext->unitFlags[scanIndex].f1 == 1) {
            if (transitionContext->unitFlags[scanIndex].f2 == 0) unitResourceEntry->unitKey = 0;
        }
        unitResourceEntry->resourceFlags |= 4;
        if (k != 0) MenuGraphics_ResetUnitResourceSlot(k);
        scanIndex++;
c3d:
        if (scanIndex < transitionContext->transitionUnitCount) goto b3d;
        scanIndex = 0;
        goto c3e;
b3e:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[scanIndex].unit, transitionContext->replacementUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[scanIndex].unit);
        }
        scanIndex++;
c3e:
        if (scanIndex < 9) goto b3e;
        MenuGraphics_EnsureUnitStripTransfers(transitionContext->replacementUnits);
        transitionUnitSkipCount = 0;
        scanIndex = 0;
        goto c3f;
b3f:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[scanIndex];
        if (scanIndex < 4) {
            stripSlot->unit = 0;
        } else {
            transitionUnitIndex = 0;
            goto c3g;
b3g:
            k = transitionContext->transitionUnits[transitionUnitIndex];
            h = transitionUnitSkipCount + scanIndex;
            if ((s32)h < 9) {
                { u32 shiftedSlotUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[h].unit; if (shiftedSlotUnit == k) transitionUnitSkipCount = transitionUnitSkipCount + 1; }
            }
            transitionUnitIndex++;
c3g:
            if (transitionUnitIndex < transitionContext->transitionUnitCount) goto b3g;
            stripSlot->unit = transitionContext->replacementUnits[scanIndex];
            stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & 1) != 0;
            stripSlot->x = gMenuGraphicsUnitStripFirstSlotX[scanIndex + transitionUnitSkipCount];
            stripSlot->targetX = gMenuGraphicsUnitStripFirstSlotX[scanIndex];
            if (scanIndex == 4) {
                stripSlot->xStep = FX_DivS32((stripSlot->targetX - stripSlot->x) * 2, 10);
            } else {
                stripSlot->xStep = FX_DivS32(stripSlot->targetX - stripSlot->x, 10);
            }
            stripSlot->affineIndex = 0;
            MenuGraphics_RebuildUnitStatusIconSelection(stripSlot->statusIconState, stripSlot->unit);
        }
        scanIndex++;
c3f:
        if (scanIndex < 9) goto b3f;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 2;
        transitionContext->transitionPending = 0;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.centerScaleUpdateEnabled != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 = 0x1000;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = 0x500;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleFx12 = 0x2000;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12 = 0x200;
        }
        MenuGraphics_RefreshUnitStripFlagBits();
        return;
    case 4:
        exitMovementComplete = 1;
        exitSlotIndex = 0;
        goto c4;
b4:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[exitSlotIndex];
        if (stripSlot->xStep != 0) {
            exitMovementComplete = 0;
            if ((s32)((u32)(stripSlot->x + stripSlot->xStep - stripSlot->targetX) * (u32)(stripSlot->x - stripSlot->targetX)) <= 0) {
                stripSlot->x = stripSlot->targetX;
                stripSlot->xStep = 0;
            } else {
                stripSlot->x += stripSlot->xStep;
            }
        }
        exitSlotIndex++;
c4:
        if (exitSlotIndex < 9) goto b4;
        if (exitMovementComplete != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.centerScaleUpdateEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 0;
            gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 6;
            MI_CpuFill8(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix, 0, 0x1b0);
            MenuGraphics_ReleaseStateWhenReadsComplete();
            MenuGraphics_InitializeState();
        }
        MenuGraphics_ClearStatusTextObject();
        return;
    case 5:
    L5:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.previewTaskHandle == 0) {
            previewTransitionContext = (MenuGraphicsUnitListTransitionView *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.transitionPending;
            previewRequested = 0;
            isFirstPreviewRequest = 1;
            transitionUnitIndex = 0;
            goto c5;
b5:
            h = previewTransitionContext->transitionUnits[transitionUnitIndex];
            if (previewTransitionContext->unitFlags[transitionUnitIndex].f0 == 0 && previewTransitionContext->unitFlags[transitionUnitIndex].f1 == 0 && previewTransitionContext->unitFlags[transitionUnitIndex].f2 == 0 && previewTransitionContext->unitFlags[transitionUnitIndex].f4 == 1 && previewTransitionContext->unitFlags[transitionUnitIndex].f3 == 1) {
                MenuGraphics_AppendUnitPreview(h, isFirstPreviewRequest);
                previewRequested = 1;
                isFirstPreviewRequest = 0;
            }
            transitionUnitIndex++;
c5:
            if (transitionUnitIndex < previewTransitionContext->transitionUnitCount) goto b5;
            if (previewRequested == 0) goto L3b;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.previewTaskHandle = Task_Create(3, MenuGraphics_RunMirroredUnitPreviewSequence, 0x2000, 0xaf);
            gMenuGraphicsSubDisplayTransitionOffsetX.mirroredPreviewSequenceComplete = 0;
        }
        if (gMenuGraphicsSubDisplayTransitionOffsetX.mirroredPreviewSequenceComplete == 0) return;
        *(volatile s32 *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.previewTaskHandle = 0;
        goto L3b;
    }
}
