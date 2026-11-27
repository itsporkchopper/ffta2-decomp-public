#include "types.h"
extern s32 MenuGraphics_GetSelectedUnit(void);
extern void UnitActor_RebuildStatusIconSelection(s32 a, void *b, s32 c);
void MenuGraphics_RebuildUnitStatusIconSelection(u8 *o, s32 a)
{
    s32 m = 1;
    s32 r = MenuGraphics_GetSelectedUnit();
    if (a == 0) {
        o[0x14] = 0;
        return;
    }
    if (a == r) m = 0;
    UnitActor_RebuildStatusIconSelection(a, o, m);
}
