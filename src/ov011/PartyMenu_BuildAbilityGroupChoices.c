#include "ability_data.h"

typedef struct { u8 bit0 : 1; } AbilityGroupRaceBits;
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off

typedef struct {
    s16 displayedChoiceIndex;
    s16 choiceCount;
    u32 abilityGroupIds[32];
} PartyMenuAbilityGroupChoiceList;

typedef struct {
    u8 pad0[0x208];
    s32 abilityListMode;
    u8 pad20c[0x218 - 0x20c];
    PartyMenuAbilityGroupChoiceList *rowStorage;
} PartyMenuAbilityWindowAccess;

typedef struct {
    u32 w0;
    u32 w4;
} UnitDataGroupMaskView;

extern u8 *PartyMenu_GetSelectedEntry(PartyMenuAbilityWindowAccess *);
extern void PartyMenu_ShowAbilityGroupMessagePanel(PartyMenuAbilityWindowAccess *);
extern u32 Unit_GetProperty(u8 *, s32);
extern s32 PartyMenu_GetEntryMode(void);
extern s32 Unit_HasFixedLoadoutAbilityGroup(u8 *);
extern void AbilityGroup_CopyUnitMask(void *, UnitDataGroupMaskView *);
extern s32 BitArray_Test(UnitDataGroupMaskView *, u32);
extern s32 Unit_SummarizeAbilityGroupLearning(u8 *, u32, u32 *);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, void *);
extern s32 PartyMenu_CompareAbilityGroupChoices(s32 *, s32 *);
extern u8 PartyMenu_GetAbilityGroupSelector(PartyMenuAbilityWindowAccess *);
extern s32 UiTextPanel_SetNormalBrightnessById(s32, s32);

s32 PartyMenu_BuildAbilityGroupChoices(PartyMenuAbilityWindowAccess *self) {
    PartyMenuAbilityGroupChoiceList *choiceList;
    AbilityGroupData *groupRecord;
    u8 *unit;
    s32 k;
    u32 race;
    u32 a10;
    s32 markedAbilityCount;
    u32 x;
    s32 abilityListMode;
    s32 z;
    struct { UnitDataGroupMaskView unitMask; u32 learningTotals; } groupScratch;
    u8 workspace[100];
    unit = PartyMenu_GetSelectedEntry(self);
    choiceList = self->rowStorage;
    z = 0;
    choiceList->displayedChoiceIndex = z;
    abilityListMode = self->abilityListMode;
    if (abilityListMode != 0x63 && abilityListMode != 0x64 && abilityListMode != 0x65) goto go;
    choiceList->choiceCount = 0;
    return 0;
go:
    PartyMenu_ShowAbilityGroupMessagePanel(self);
    race = (u8)Unit_GetProperty(unit, 5);
    a10 = (u8)Unit_GetProperty(unit, 0xa);
    if (PartyMenu_GetEntryMode() == 3) {
        x = (u8)Unit_GetProperty(unit, 0xa);
        if (x != 0) {
            choiceList->abilityGroupIds[choiceList->choiceCount] = x;
            choiceList->choiceCount = choiceList->choiceCount + 1;
        }
        x = (u8)Unit_GetProperty(unit, 0xb);
        if (x != 0) {
            choiceList->abilityGroupIds[choiceList->choiceCount] = x;
            choiceList->choiceCount = choiceList->choiceCount + 1;
        }
        if (Unit_HasFixedLoadoutAbilityGroup(unit) != 0) {
            choiceList->abilityGroupIds[choiceList->choiceCount] = 0x56;
            choiceList->choiceCount = choiceList->choiceCount + 1;
        }
    } else {
        k = 1;
        goto c1;
    b1:
        if (choiceList->choiceCount >= 0x20) {
            goto done;
        }
        groupRecord = AbilityGroup_GetData(k);
        AbilityGroup_CopyUnitMask((u8 *)groupRecord + 4, &groupScratch.unitMask);
        if (BitArray_Test(&groupScratch.unitMask, race) != 0 || ((AbilityGroupRaceBits *)groupRecord->groupMaskBytes)->bit0) {
            markedAbilityCount = Unit_SummarizeAbilityGroupLearning(unit, (u8)k, &groupScratch.learningTotals);
            if (k == a10 || ((AbilityGroupRaceBits *)groupRecord->groupMaskBytes)->bit0 || markedAbilityCount != 0) {
                choiceList->abilityGroupIds[choiceList->choiceCount] = k & 0xff;
                choiceList->choiceCount = choiceList->choiceCount + 1;
            }
        }
        k++;
    c1:
        if (k < 0x60) goto b1;
    }
done:
    Array_SortRecordsWithWorkspace(workspace, choiceList->abilityGroupIds, 4, choiceList->choiceCount, PartyMenu_CompareAbilityGroupChoices);
    a10 = PartyMenu_GetAbilityGroupSelector(self);
    k = z;
    goto c2;
b2:
    if (a10 == choiceList->abilityGroupIds[k]) {
        choiceList->displayedChoiceIndex = k;
        goto fin;
    }
    k++;
c2:
    if (k < choiceList->choiceCount) goto b2;
fin:
    x = choiceList->choiceCount <= 1 ? 0 : (x = 0, 1);
    return UiTextPanel_SetNormalBrightnessById(0x25, x);
}
