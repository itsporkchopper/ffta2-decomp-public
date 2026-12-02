#include "pad.h"
#include "clan_pub.h"

extern void MenuGraphics_RequestUnitStripScroll(u32 scrollMode);

void ClanPub_HandleUnitScrollInput(ClanPubWindow *window)
{
    u32 pressedKeys, repeatedKeys, scrollCommand;
    if (window->flags.noRosterUnits != 0) {
        return;
    }
    pressedKeys = Pad_GetPressed();
    repeatedKeys = Pad_GetRepeat();
    if (pressedKeys & 0x200) {
        scrollCommand = 1;
    } else if (pressedKeys & 0x100) {
        scrollCommand = 2;
    } else if (repeatedKeys & 0x200) {
        scrollCommand = 3;
    } else if (repeatedKeys & 0x100) {
        scrollCommand = 4;
    } else {
        return;
    }
    window->flags.unitSelectionRetryPending = 0;
    MenuGraphics_RequestUnitStripScroll(scrollCommand);
}
