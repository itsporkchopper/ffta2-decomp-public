#include "clan_pub.h"

extern BOOL MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 entryId);
extern void MenuGraphics_SetUnitStripEntryFlag(u32 unit, s32 markValue);

#pragma opt_strength_reduction off
void ClanPub_UpdateSelectedEntryUnitStripFlags(ClanPubWindow *clanPubWindow)
{
    ClanPubWindow *entryBase;
    s32 i = 0;
    s32 j;
    s32 slotCount;
    goto cond;
body:
    if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(clanPubWindow->entryGroup.entryIds[i]) == 0) {
        entryBase = (ClanPubWindow *)((u8 *)clanPubWindow + i * sizeof(ClanPubEntry));
        slotCount = entryBase->entries[0].prefix.nonzeroSlotCount;
        if (slotCount != 0) {
            j = 0;
            goto c2;
b2:
            if (entryBase->entries[0].prefix.slotUnits[j] != 0) {
                if (i == clanPubWindow->selectedEntryIndex) {
                    MenuGraphics_SetUnitStripEntryFlag(entryBase->entries[0].prefix.slotUnits[j], 1);
                } else {
                    MenuGraphics_SetUnitStripEntryFlag(entryBase->entries[0].prefix.slotUnits[j], 0);
                }
            }
            j++;
c2:
            if (j < slotCount) goto b2;
        }
    }
    i++;
cond:
    if (i < clanPubWindow->entryCount) goto body;
}
#pragma opt_strength_reduction reset
