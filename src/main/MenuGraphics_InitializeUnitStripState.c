#include "types.h"
typedef struct {
    u8 p0[0x1b0]; s32 stripState; u8 p1[4]; s32 primaryScaleFx12; u8 p2[4]; s32 secondaryScaleFx12;
    u8 p3[0x6bc - 0x1c4]; s32 centerScaleUpdateEnabled; u8 selectedOrderPosition; u8 lastDigitOrderPosition; u8 p4[2]; s32 tensDigitTileIndex; s32 onesDigitTileIndex; s32 statusTextObjectId; s32 detailTextObjectId; u8 cachedStatusFlag; u8 p5; u8 stripDisplayMode;
} MenuGraphicsUnitStripInitializationPrefixView;
extern MenuGraphicsUnitStripInitializationPrefixView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u8 gMenuGraphicsUnitPropertyIconStates[];
extern void MI_CpuFill8(void *destination, u32 value, u32 byteCount);
#pragma opt_strength_reduction off
void MenuGraphics_InitializeUnitStripState(void)
{
    u32 stripSlotIndex;
    MI_CpuFill8(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix, 0, 0x868);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleFx12 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.cachedStatusFlag = 0xff;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusTextObjectId = -1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.detailTextObjectId = -1;
    stripSlotIndex = 0;
    goto cond;
body:
    gMenuGraphicsUnitPropertyIconStates[stripSlotIndex] = 1;
    stripSlotIndex++;
cond:
    if (stripSlotIndex < 9) goto body;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.centerScaleUpdateEnabled = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.lastDigitOrderPosition = 0xff;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.tensDigitTileIndex = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.onesDigitTileIndex = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode = 0;
}
