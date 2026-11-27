#include "types.h"
extern struct { u8 pad[0x1b0]; s32 f1b0; s32 f1b4; s32 f1b8; s32 f1bc; s32 f1c0; s32 f1c4; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void MenuGraphics_ClearStatusTextObject(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
void MenuGraphics_BeginUnitStripRecenter(s32 a) {
    switch (a) {
    case 0:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b8 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1bc = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c0 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c4 = 0x200;
        break;
    case 1:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b8 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1bc = 0;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c0 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c4 = 0;
        break;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 = 2;
    MenuGraphics_ClearStatusTextObject();
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b4 = 0;
}
