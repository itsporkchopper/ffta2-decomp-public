#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 Unit_IsEligibleForCurrentOrderSelection(u32);
extern void Battle_RebuildUnitOrderList(void *, u32);
extern void MenuGraphics_RecenterUnitOrderStrip(u32);
void Battle_RefreshCurrentUnitOrderStrip(s32 a)
{
    if (Unit_IsEligibleForCurrentOrderSelection(*(u32 *)(Battle_GetContext() + 0xc918)) == 0) {
        *(u32 *)(Battle_GetContext() + 0xc918) = 0;
        return;
    }
    Battle_RebuildUnitOrderList(Battle_GetContext() + 0x9db8, 0);
    if (a == 0) return;
    MenuGraphics_RecenterUnitOrderStrip(0);
}
