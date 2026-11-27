#include "types.h"
typedef struct { u8 pad[0x4c8c]; u32 f4c8c; u8 f4c90; u8 pad2[0x520 - 0x5]; } Blk;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad[0x56d8]; u32 f56d8; } *gMenuGraphicsUnitResourceState;
extern struct { u32 f0; u8 pad[0xbc]; u32 fc0; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s32 MenuGraphics_FindUnitTransferSlot(u32);
extern void MenuGraphics_QueueUnitResourceTransfers(void);
void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void) {
    u8 i;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsUnitResourceState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) return;
    gMenuGraphicsUnitResourceState->f56d8 = 0;
    i = 0;
    goto cond;
body:
    *(u32 *)((u8 *)gMenuGraphicsUnitResourceState + i * 0x520 + 0x4c8c) = 0;
    *(u8 *)((u8 *)gMenuGraphicsUnitResourceState + i * 0x520 + 0x4c90) = 0;
    i++;
cond:
    if (i < 3) goto body;
    if (MenuGraphics_FindUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f0) != 0) MenuGraphics_QueueUnitResourceTransfers();
    if (MenuGraphics_FindUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fc0) != 0) MenuGraphics_QueueUnitResourceTransfers();
}
