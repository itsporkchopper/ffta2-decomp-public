#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u32 slotIndex : 6; u32 mid : 22; u32 f : 4; } EfxPoolSequenceStartHandleView;
typedef struct EfxPoolSequenceStartInstanceView {
    u8 pad0[0x10];
    u8 b10[0x1df];
    u8 initialDataByteCount;
    u8 pad1f0[0x2c];
    u8 cameraFocusTileX, cameraFocusTileY;
    u8 pad21e[0xa];
    u32 f228;
} EfxPoolSequenceStartInstanceView;
typedef struct EfxPoolSequenceStartEntryView {
    u32 handle, w4;
    EfxPoolSequenceStartInstanceView *instance;
    u32 pad[2];
    u16 h14;
    u8 b16, b17;
    struct EfxPoolSequenceStartEntryView *next, *prev;
    u32 pad2[2];
} EfxPoolSequenceStartEntryView;
typedef struct { EfxPoolSequenceStartEntryView entries[16]; EfxPoolSequenceStartEntryView *first, *last, *free; } EfxPoolSequenceStartPoolView;
typedef struct {
    u32 handle;
    u8 sequenceSelector, primaryAttachmentSlotCode, cameraFocusTileX, cameraFocusTileY;
    u8 reorderPrimaryAttachment : 1;
    u8 rem : 7;
} EfxPoolSequenceStartRequestView;
extern EfxPoolSequenceStartPoolView gEfxPoolEntryAndLoadStatePrefix;
extern void EfxCommand_ArmNextMultiTargetSignalOverride(u8);
extern BOOL EfxPool_StartSequence(u32, s32);
static inline EfxPoolSequenceStartEntryView *find(u32 handle)
{
    EfxPoolSequenceStartEntryView *entry;
    EfxPoolSequenceStartHandleView *handleBits = (EfxPoolSequenceStartHandleView *)&handle;
    if (handleBits->slotIndex >= 16) entry = 0;
    else {
        entry = &gEfxPoolEntryAndLoadStatePrefix.entries[handleBits->slotIndex];
        if (entry->handle != handle) entry = 0;
    }
    return entry;
}
BOOL EfxPool_StartSequenceWithParameters(EfxPoolSequenceStartRequestView *request)
{
    EfxPoolSequenceStartEntryView *entry;
    EfxPoolSequenceStartInstanceView *instance;
    s32 attachmentIndex;
    u8 previousPrimaryAttachmentSlotCode, nextSignalOverrideSlotCode;
    entry = find(request->handle);
    if (entry == 0) return 0;
    instance = entry->instance;
    if (instance == 0) return 0;
    if (request->reorderPrimaryAttachment == 1) {
        instance->f228 &= ~0x100;
        previousPrimaryAttachmentSlotCode = instance->b10[0];
        instance->b10[0] = request->primaryAttachmentSlotCode;
        nextSignalOverrideSlotCode = instance->b10[1];
        attachmentIndex = 1;
        goto cond;
    body:
        if (request->primaryAttachmentSlotCode == instance->b10[attachmentIndex]) {
            instance->b10[attachmentIndex] = previousPrimaryAttachmentSlotCode;
            if (attachmentIndex == instance->initialDataByteCount - 1) nextSignalOverrideSlotCode = 0;
            else nextSignalOverrideSlotCode = instance->b10[attachmentIndex + 1];
            goto done;
        }
        attachmentIndex++;
    cond:
        if (attachmentIndex < instance->initialDataByteCount) goto body;
    done:
        EfxCommand_ArmNextMultiTargetSignalOverride(nextSignalOverrideSlotCode);
    } else {
        instance->f228 |= 0x100;
    }
    instance->cameraFocusTileX = request->cameraFocusTileX;
    instance->cameraFocusTileY = request->cameraFocusTileY;
    return EfxPool_StartSequence(request->handle, request->sequenceSelector);
}
