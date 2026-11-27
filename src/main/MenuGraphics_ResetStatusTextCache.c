#include "types.h"
typedef struct { u8 p0[0x6d0]; s32 f6d0; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
typedef struct { u8 p[0xc2]; u16 fc2; } H;
extern H gMenuGraphicsQueuedUnitStripShiftRequests20To23TailStorage;
extern u8 gMenuGraphicsDetailTextObjectId[];
extern void Obj_DestroyById(void *p);
void MenuGraphics_ResetStatusTextCache(u16 v)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d0 != -1) Obj_DestroyById(gMenuGraphicsDetailTextObjectId);
    gMenuGraphicsQueuedUnitStripShiftRequests20To23TailStorage.fc2 = v;
}
