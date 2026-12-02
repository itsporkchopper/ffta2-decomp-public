#pragma opt_lifetimes off
#include "save_data.h"

typedef struct {
    u16 id;
    u8 requiredCount;
    u8 pad;
} MenuWidgetItemRequirement;
typedef struct {
    u8 savedValueIndex;
    u8 requiredValue;
} MenuWidgetValueRequirement;
typedef struct {
    u8 mode;
    u8 pad1[3];
    s32 valueThreshold;
    u8 itemRequirementCount;
    u8 pad2;
    MenuWidgetItemRequirement itemRequirements[2];
    u8 valueRequirementCount;
    MenuWidgetValueRequirement valueRequirements[4];
} MenuWidgetEntryRequirementsAccess;

extern u8 gMenuWidgetListRowVisibilityGroup0Storage[];
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 Inventory_GetOwnedMinusEquippedCount(u32 itemId);

#pragma opt_strength_reduction off
u32 MenuWidget_ClassifyEntryGroupDeficits(MenuWidgetEntryRequirementsAccess *requirements)
{
    u8 savedValues[4];
    u8 deficitCodes[6];
    enum { I_MIN = -2147483647, I_MAX = 2147483647 } i;
    u32 unmetCount;
    deficitCodes[0] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b4];
    deficitCodes[1] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b5];
    deficitCodes[2] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b6];
    deficitCodes[3] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b7];
    deficitCodes[4] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b8];
    deficitCodes[5] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b9];
    if (requirements->mode == 1) {
        i = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->chargeAmount;
    } else {
        i = (s32)SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil;
    }
    if (i < requirements->valueThreshold) {
        return 1;
    }
    unmetCount = 0;
    i = requirements->itemRequirementCount - 1;
    goto c1;
b1:
    if (Inventory_GetOwnedMinusEquippedCount(requirements->itemRequirements[i].id) < requirements->itemRequirements[i].requiredCount) {
        unmetCount = (u8)(unmetCount + 1);
    }
    i--;
c1:
    if (i >= 0) goto b1;
    if (unmetCount != 0) {
        return deficitCodes[unmetCount - 1];
    }
    savedValues[0] = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[0];
    savedValues[1] = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[1];
    savedValues[2] = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[2];
    savedValues[3] = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[3];
    unmetCount = 0;
    i = requirements->valueRequirementCount - 1;
    goto c2;
b2:
    if (savedValues[requirements->valueRequirements[i].savedValueIndex] < requirements->valueRequirements[i].requiredValue) {
        unmetCount = (u8)(unmetCount + 1);
    }
    i--;
c2:
    if (i >= 0) goto b2;
    if (unmetCount != 0) {
        return (deficitCodes + 2)[unmetCount - 1];
    }
    return 0;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
