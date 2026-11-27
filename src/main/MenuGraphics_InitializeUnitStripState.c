#include "types.h"
typedef struct {
    u8 p0[0x1b0]; s32 f1b0; u8 p1[4]; s32 f1b8; u8 p2[4]; s32 f1c0;
    u8 p3[0x6bc - 0x1c4]; s32 f6bc; u8 f6c0; u8 f6c1; u8 p4[2]; s32 f6c4; s32 f6c8; s32 f6cc; s32 f6d0; u8 f6d4; u8 p5; u8 f6d6;
} G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u8 gMenuGraphicsUnitPropertyIconStates[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
#pragma opt_strength_reduction off
void MenuGraphics_InitializeUnitStripState(void)
{
    u32 i;
    MI_CpuFill8(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix, 0, 0x868);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b8 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c0 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d4 = 0xff;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6cc = -1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d0 = -1;
    i = 0;
    goto cond;
body:
    gMenuGraphicsUnitPropertyIconStates[i] = 1;
    i++;
cond:
    if (i < 9) goto body;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6bc = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c1 = 0xff;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c4 = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c8 = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d6 = 0;
}
