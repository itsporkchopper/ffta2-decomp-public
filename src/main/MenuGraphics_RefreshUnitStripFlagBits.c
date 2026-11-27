#include "types.h"
typedef struct { u8 pad[0x6d6]; u8 f6d6; u8 f6d7; } H;
typedef struct { u8 f0 : 1; } F;
extern H gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern F gMenuGraphicsUnitStripFlagOneStorage[];
extern void Battle_CopyCachedUnitOrder(u32 *out, u32 i, u32 n);
extern u32 Unit_GetProperty(u32 o, u32 n);
static inline s32 f1(u32 o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
void MenuGraphics_RefreshUnitStripFlagBits(void)
{
    u32 o;
    u8 i;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d6 != 0) return;
    i = 0;
    goto cond;
body:
    Battle_CopyCachedUnitOrder(&o, i, 1);
    if (f1(o)) {
        gMenuGraphicsUnitStripFlagOneStorage[i].f0 = 1;
    } else {
        gMenuGraphicsUnitStripFlagOneStorage[i].f0 = 0;
    }
    i++;
cond:
    if (i < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d7) goto body;
}
