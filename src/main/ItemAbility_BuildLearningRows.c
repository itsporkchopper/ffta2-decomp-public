#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#include "types.h"
typedef struct {
    u8 p0[0x12];
    u8 b12;
    u8 p13[8];
    u8 firstLabelId, secondLabelId, thirdLabelId;
    u16 firstAbilityId, secondAbilityId, thirdAbilityId;
} ItemAbilityFieldsView;
extern void MI_CpuFill8(void *, u32, u32);
extern ItemAbilityFieldsView *ItemData_GetRecord(u32);
extern u32 Unit_GetProperty(u32, u32);
extern u32 JobLabel_FindUnitTypeForAbility(u32, u32);
extern u32 UnitType_FindAbilityEntryIndex(u32, u32);
extern u8 *Unit_GetAbilityProgressPointer(u32, u32, u32, u32, s32 *, s32 *, u32);
u32 ItemAbility_BuildLearningRows(u32 unit, u32 itemId, u32 clearRowCount, u8 *rows)
{
    ItemAbilityFieldsView *itemData;
    u32 x10;
    u8 *firstRowProgressLimit;
    s32 i;
    u32 cnt;
    u32 f;
    u32 abilityId;
    u32 r11;
    u8 *row;
    u8 *abilityProgress;
    u32 off;
    u32 t;
    s32 progressLimit;
    s32 v30;
    u16 abilityIds[3];
    u8 labelIds[3];
    cnt = 0;
    progressLimit = 0;
    v30 = 0;
    MI_CpuFill8(rows, 0, clearRowCount * 12);
    if (itemId < 1 || itemId > 0x19b) return 0;
    itemData = ItemData_GetRecord(itemId);
    abilityIds[0] = itemData->firstAbilityId;
    abilityIds[1] = itemData->secondAbilityId;
    abilityIds[2] = itemData->thirdAbilityId;
    labelIds[0] = itemData->firstLabelId;
    labelIds[1] = itemData->secondLabelId;
    labelIds[2] = itemData->thirdLabelId;
    i = cnt;
    goto cond;
body:
    firstRowProgressLimit = rows + 10;
    abilityId = abilityIds[i];
    if (abilityId == 0 || rows == 0) goto next;
    f = 0;
    if (itemData->b12 >= 0x45 && itemData->b12 <= 0x51) {
        abilityProgress = 0;
        progressLimit = 0;
        v30 = 0;
        f = 1;
    } else {
        if ((abilityId >= 0x336 && abilityId <= 0x352) || (abilityId >= 0x353 && abilityId <= 0x37a)) {
            x10 = labelIds[i];
            r11 = Unit_GetProperty(unit, 6) & 0xff;
        } else {
            t = abilityIds[i];
            r11 = JobLabel_FindUnitTypeForAbility(t, labelIds[i]);
            x10 = UnitType_FindAbilityEntryIndex(t, r11);
        }
        abilityProgress = Unit_GetAbilityProgressPointer(unit, abilityId, x10, r11, &progressLimit, &v30, 0);
    }
    off = cnt * 12;
    row = rows + off;
    *(u16 *)(row + 4) = abilityId;
    row[9] = labelIds[i];
    firstRowProgressLimit[off] = progressLimit;
    *(u8 **)(rows + off) = abilityProgress;
    row[7] = f;
    if (abilityProgress != 0) {
        row[0xb] = *abilityProgress;
        row[8] = 1;
        row[6] = v30;
    } else if (unit != 0) {
        firstRowProgressLimit[off] = 0;
    }
    cnt = (cnt + 1) & 0xff;
next:
    i++;
cond:
    if (i < 3) goto body;
    return cnt;
}
