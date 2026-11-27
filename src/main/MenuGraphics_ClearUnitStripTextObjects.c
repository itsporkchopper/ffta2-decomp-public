#include "types.h"
typedef struct { u8 p0[0x6cc]; s32 f6cc; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u8 gMenuGraphicsStatusTextObjectId[];
extern void Obj_DestroyById(void *p);
extern void MenuGraphics_ResetStatusTextCache(u32 v);
void MenuGraphics_ClearUnitStripTextObjects(void)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6cc != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
    MenuGraphics_ResetStatusTextCache(0);
}
