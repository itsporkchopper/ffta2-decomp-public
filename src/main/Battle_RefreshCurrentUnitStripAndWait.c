#include "types.h"
typedef struct { u8 pad[0xc918]; u32 f918; } G;
extern G *Battle_GetContext(void);
extern s32 Unit_IsEligibleForCurrentOrderSelection(u32 a);
extern s32 MenuGraphics_RefreshUnitStripFromCachedOrder(void);
extern void UnitSelection_WaitUntilIdle(void *p);
typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
void Battle_RefreshCurrentUnitStripAndWait(C *c)
{
    if (Battle_GetContext()->f918 == 0)
        return;
    if (Unit_IsEligibleForCurrentOrderSelection(Battle_GetContext()->f918) == 0) {
        Battle_GetContext()->f918 = 0;
        return;
    }
w:
    if (MenuGraphics_RefreshUnitStripFromCachedOrder() == 0) {
        c->cb(1);
        goto w;
    }
    UnitSelection_WaitUntilIdle(c);
}
