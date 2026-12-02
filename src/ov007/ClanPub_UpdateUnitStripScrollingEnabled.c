#include "clan_pub.h"

extern u32 MenuGraphics_IsUnitStripScrollDisplayEnabled(void);
extern void MenuGraphics_SetUnitStripScrollingEnabled(u32 enabled);

void ClanPub_UpdateUnitStripScrollingEnabled(ClanPubWindow *clanPubWindow, u32 enabled)
{
    if (clanPubWindow->flags.noRosterUnits != 0) {
        return;
    }
    if (enabled != MenuGraphics_IsUnitStripScrollDisplayEnabled()) {
        MenuGraphics_SetUnitStripScrollingEnabled(enabled);
    }
}
