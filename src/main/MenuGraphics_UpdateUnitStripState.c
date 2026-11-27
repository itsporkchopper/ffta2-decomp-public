#include "types.h"
typedef struct { u32 unit; s16 x; s16 y; s16 yVelocity; s16 targetX; s16 xStep; u8 pad[2]; u8 statusIconState[0x1c]; u8 b2c; u8 unitMaskOneSet : 1; u8 pad2[2]; } E;
typedef struct {
    E stripSlots[9];
    s32 stripState; u32 pad0; s32 f1b8; s32 f1bc; s32 f1c0; s32 f1c4; u8 transitionPending; u8 transitionUnitCount;
    u8 p1[0x6bc - 0x1ca];
    s32 f6bc; u8 b6c0; u8 b6c1; u8 p2[0x6d5 - 0x6c2]; u8 b6d5;
    u8 p3[0x76d - 0x6d6]; u8 b76d;
    u8 p4[0x860 - 0x76e]; s32 previewTaskHandle;
    u32 fb0 : 1; u32 fb1 : 1; u32 fb2 : 1; u32 fb3 : 1; u32 fb4 : 1; u32 fb5 : 1; u32 fb6 : 1; u32 fb7 : 1;
    u32 fb8 : 1; u32 fb9 : 1; u32 fb10 : 1; u32 fb11 : 1;
} M;
typedef struct { u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 f3 : 1; u8 f4 : 1; } FL;
typedef struct { u8 b0; u8 b1; u8 p[2]; u32 transitionUnits[12]; u32 replacementUnits[9]; FL fl[16]; } X;
typedef struct { u8 pad[0x2e0]; u32 f2e0; u32 h; u32 f2e8; u32 g; u8 b2f0; u8 b2f1; u8 b2f2; u8 b2f3; } A;
typedef struct { u32 fileHandle; u32 readBuffer; } Q;
typedef struct { u8 pad[0x90]; A a[0x18]; u8 p1[0x2dc + 0x5400 - 0x90 - 0x18 * 0x2f4]; Q q[0x18]; } P;
extern P *data_0213050c;
extern M (data_02130510);
extern u32 (gMenuGraphicsUnitListTransitionPayload[]);
extern u8 (data_0213073c[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftMode[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftUnits[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftStepCount[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftStepIndex[]);
extern s16 (gMenuGraphicsUnitStripFirstSlotX[]);
extern struct { u8 pad[0x10]; s32 f10; s32 f14; u8 pad2[0x58 - 0x18]; } gMenuGraphicsSubDisplayTransitionOffsetX;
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
    A *unitResourceEntry;
    u8 allExitingSlotsReachedThreshold;
    u32 k;
    X *transitionContext;
    Q *retiredRead;
    u8 transitionUnitSkipCount;
    s32 transitionUnitIndex;
    s32 horizontalStep;
    s32 i0;
    s32 i3;
    s32 exitSlotIndex;
    s32 isFirstPreviewRequest;
    u32 k1;
    X *previewTransitionContext;
    u8 previewRequested;
    E *stripSlot;
//ENDDECL
    if (MenuGraphics_PollCachedUnitResourceLoads() == 0) return;
    i0 = 0;
    goto cq;
bq:
    retiredRead = &data_0213050c->q[i0];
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
    i0++;
cq:
    if (i0 < 0x18) goto bq;
    switch (data_02130510.stripState) {
    case 0:
        return;
    case 1:
    L1:
        if (data_02130510.transitionPending != 0) {
            data_02130510.stripState = 3;
            k1 = data_02130510.stripSlots[4].unit;
            i3 = 0;
            goto c1;
b1:
            if (k1 != gMenuGraphicsUnitListTransitionPayload[i3]) {
                data_02130510.f6bc = 0;
                goto L3;
            }
            i3++;
c1:
            if (i3 < data_02130510.transitionUnitCount) goto b1;
            k1 = 0;
            goto L3;
        }
        i0 = 0;
        goto c1b;
b1b:
        if (data_0213073c[i0 * 0x30] != 0) {
            s32 shiftStepIndex;
            u8 shiftStepCount = gMenuGraphicsFirstQueuedUnitStripShiftStepCount[i0 * 0x30];
            s32 shiftWeight;
            u32 shiftWeightFx12;
            shiftStepIndex = gMenuGraphicsFirstQueuedUnitStripShiftStepIndex[i0 * 0x30];
            if (shiftStepIndex < shiftStepCount / 2) shiftWeight = shiftStepIndex + 1; else shiftWeight = shiftStepCount - shiftStepIndex;
            if (shiftStepIndex == shiftStepCount - 1) {
                data_02130510.f6bc = 1;
                shiftWeightFx12 = (u32)shiftWeight << 12;
            } else {
                data_02130510.f6bc = 0;
                shiftWeightFx12 = (u32)shiftWeight << 12;
            }
            MenuGraphics_ShiftUnitStripEntries(*(u32 *)(gMenuGraphicsFirstQueuedUnitStripShiftMode + (u32)i0 * 0x30), gMenuGraphicsFirstQueuedUnitStripShiftUnits + (u32)i0 * 0x30, (s32)shiftWeightFx12);
            data_0213073c[i0 * 0x30] = 0;
            goto L2;
        }
        i0++;
c1b:
        if (i0 < 0x18) goto b1b;
        if (data_02130510.b6d5 != 0) {
            data_02130510.b6d5--;
        } else if (data_02130510.fb7 == 0) {
            data_02130510.fb1 = 1;
            data_02130510.fb2 = 1;
            data_02130510.fb0 = 1;
            data_02130510.fb3 = 1;
        }
        data_02130510.f1b8 = 0x2000;
        MenuGraphics_UpdateUnitAnimationAndPalettes();
        data_02130510.fb11 = 0;
        return;
    case 2:
    L2:
        resumeIdleState = 1;
        i0 = 0;
        goto c2;
b2:
        stripSlot = &data_02130510.stripSlots[i0];
        horizontalStep = stripSlot->xStep;
        if (horizontalStep == 0) {
            if (i0 == 4 && data_02130510.f6bc != 0) {
                resumeIdleState = 0;
                data_02130510.f1b8 += (u32)data_02130510.f1bc;
                if (data_02130510.f1b8 >= 0x2000 && data_02130510.f1bc >= 0) {
                    if (data_02130510.f1bc != 0) Sound_PlayMenuEffect(8);
                    data_02130510.f1b8 = 0x2000;
                    resumeIdleState = 1;
                    data_02130510.f1bc = 0;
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
        i0++;
c2:
        if (i0 < 9) goto b2;
        if (resumeIdleState != 0) {
            data_02130510.f6bc = 1;
            data_02130510.stripState = 1;
            MenuGraphics_EnableUnitAnimationAdvance();
            MenuGraphics_RefreshUnitStripFlagBits();
            goto L1;
        }
        data_02130510.fb11 = 1;
        return;
    case 3:
    L3:
        transitionContext = (X *)&data_02130510.transitionPending;
        allExitingSlotsReachedThreshold = 1;
        transitionUnitIndex = 0;
        goto c3;
b3:
        h = transitionContext->transitionUnits[transitionUnitIndex];
        i3 = 0;
        goto c3b;
b3b:
        stripSlot = &data_02130510.stripSlots[i3];
        if (stripSlot->unit == h) {
            stripSlot->y += stripSlot->yVelocity;
            stripSlot->yVelocity += 1;
            if (stripSlot->y < 0xe8) allExitingSlotsReachedThreshold = 0;
        }
        i3++;
c3b:
        if (i3 < 9) goto b3b;
        if (h == data_02130510.stripSlots[4].unit) {
            data_02130510.fb1 = 0;
            MenuGraphics_ClearStatusTextObject();
            MenuGraphics_ResetStatusTextCache(0);
            data_02130510.fb2 = 0;
        }
        transitionUnitIndex++;
c3:
        if (transitionUnitIndex < transitionContext->b1) goto b3;
        if (allExitingSlotsReachedThreshold == 0) return;
        if (data_02130510.b76d == 1) {
            data_02130510.stripState = 5;
            goto L5;
        }
    L3b:
        i3 = 0;
        goto c3c;
b3c:
        stripSlot = &data_02130510.stripSlots[i3];
        stripSlot->y = 0xb8;
        stripSlot->yVelocity = 0;
        i3++;
c3c:
        if (i3 < 9) goto b3c;
        transitionContext = (X *)&data_02130510.transitionPending;
        i3 = 0;
        goto c3d;
b3d:
        h = transitionContext->transitionUnits[i3];
        k = MenuGraphics_FindUnitResourceSlot(h);
        unitResourceEntry = &data_0213050c->a[MenuGraphics_FindUnitResourceBufferIndex(h)];
        if (transitionContext->fl[i3].f0 == 1 || transitionContext->fl[i3].f1 == 1) {
            if (transitionContext->fl[i3].f2 == 0) unitResourceEntry->f2e0 = 0;
        }
        unitResourceEntry->b2f2 |= 4;
        if (k != 0) MenuGraphics_ResetUnitResourceSlot(k);
        i3++;
c3d:
        if (i3 < transitionContext->b1) goto b3d;
        i3 = 0;
        goto c3e;
b3e:
        if (Array_ContainsPointer(data_02130510.stripSlots[i3].unit, transitionContext->replacementUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(data_02130510.stripSlots[i3].unit);
        }
        i3++;
c3e:
        if (i3 < 9) goto b3e;
        MenuGraphics_EnsureUnitStripTransfers(transitionContext->replacementUnits);
        transitionUnitSkipCount = 0;
        i3 = 0;
        goto c3f;
b3f:
        stripSlot = &data_02130510.stripSlots[i3];
        if (i3 < 4) {
            stripSlot->unit = 0;
        } else {
            transitionUnitIndex = 0;
            goto c3g;
b3g:
            k = transitionContext->transitionUnits[transitionUnitIndex];
            h = transitionUnitSkipCount + i3;
            if ((s32)h < 9) {
                { u32 w = data_02130510.stripSlots[h].unit; if (w == k) transitionUnitSkipCount = transitionUnitSkipCount + 1; }
            }
            transitionUnitIndex++;
c3g:
            if (transitionUnitIndex < transitionContext->b1) goto b3g;
            stripSlot->unit = transitionContext->replacementUnits[i3];
            stripSlot->unitMaskOneSet = (Unit_GetProperty(stripSlot->unit, 8) & 1) != 0;
            stripSlot->x = gMenuGraphicsUnitStripFirstSlotX[i3 + transitionUnitSkipCount];
            stripSlot->targetX = gMenuGraphicsUnitStripFirstSlotX[i3];
            if (i3 == 4) {
                stripSlot->xStep = FX_DivS32((stripSlot->targetX - stripSlot->x) * 2, 10);
            } else {
                stripSlot->xStep = FX_DivS32(stripSlot->targetX - stripSlot->x, 10);
            }
            stripSlot->b2c = 0;
            MenuGraphics_RebuildUnitStatusIconSelection(stripSlot->statusIconState, stripSlot->unit);
        }
        i3++;
c3f:
        if (i3 < 9) goto b3f;
        data_02130510.stripState = 2;
        transitionContext->b0 = 0;
        if (data_02130510.f6bc != 0) {
            data_02130510.f1b8 = 0x1000;
            data_02130510.f1bc = 0x500;
            data_02130510.f1c0 = 0x2000;
            data_02130510.f1c4 = 0x200;
        }
        MenuGraphics_RefreshUnitStripFlagBits();
        return;
    case 4:
        exitMovementComplete = 1;
        exitSlotIndex = 0;
        goto c4;
b4:
        stripSlot = &data_02130510.stripSlots[exitSlotIndex];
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
            data_02130510.f6bc = 1;
            data_02130510.stripState = 0;
            gMenuGraphicsSubDisplayTransitionOffsetX.f14 = 6;
            MI_CpuFill8(&data_02130510, 0, 0x1b0);
            MenuGraphics_ReleaseStateWhenReadsComplete();
            MenuGraphics_InitializeState();
        }
        MenuGraphics_ClearStatusTextObject();
        return;
    case 5:
    L5:
        if (data_02130510.previewTaskHandle == 0) {
            previewTransitionContext = (X *)&data_02130510.transitionPending;
            previewRequested = 0;
            isFirstPreviewRequest = 1;
            transitionUnitIndex = 0;
            goto c5;
b5:
            h = previewTransitionContext->transitionUnits[transitionUnitIndex];
            if (previewTransitionContext->fl[transitionUnitIndex].f0 == 0 && previewTransitionContext->fl[transitionUnitIndex].f1 == 0 && previewTransitionContext->fl[transitionUnitIndex].f2 == 0 && previewTransitionContext->fl[transitionUnitIndex].f4 == 1 && previewTransitionContext->fl[transitionUnitIndex].f3 == 1) {
                MenuGraphics_AppendUnitPreview(h, isFirstPreviewRequest);
                previewRequested = 1;
                isFirstPreviewRequest = 0;
            }
            transitionUnitIndex++;
c5:
            if (transitionUnitIndex < previewTransitionContext->b1) goto b5;
            if (previewRequested == 0) goto L3b;
            data_02130510.previewTaskHandle = Task_Create(3, MenuGraphics_RunMirroredUnitPreviewSequence, 0x2000, 0xaf);
            gMenuGraphicsSubDisplayTransitionOffsetX.f10 = 0;
        }
        if (gMenuGraphicsSubDisplayTransitionOffsetX.f10 == 0) return;
        *(volatile s32 *)&data_02130510.previewTaskHandle = 0;
        goto L3b;
    }
}
