#include "types.h"
typedef struct { u8 p0[0x6cc]; s32 f6cc; u8 p1[4]; u8 f6d4; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u8 gMenuGraphicsStatusTextObjectId[];
extern void Obj_DestroyById(void *p);
void MenuGraphics_ClearStatusTextObject(void)
{
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d4 = 0xff;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6cc != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
}
