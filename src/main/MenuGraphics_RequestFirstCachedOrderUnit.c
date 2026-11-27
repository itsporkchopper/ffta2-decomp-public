#include "types.h"
extern struct { u8 pad[0x50]; s32 f50; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern void Battle_CopyCachedUnitOrderFromStart(s32 *, s32);
extern s32 MenuGraphics_RequestUnitSelection(s32);
#pragma opt_propagation off
s32 MenuGraphics_RequestFirstCachedOrderUnit(void) {
    s32 v; s32 r; s32 t;
    Battle_CopyCachedUnitOrderFromStart(&v, 1);
    t = v;
    gMenuGraphicsLowerSubDisplayTextObjectId.f50 = 0;
    r = MenuGraphics_RequestUnitSelection(t);
    gMenuGraphicsLowerSubDisplayTextObjectId.f50 = 1;
    return r;
}
