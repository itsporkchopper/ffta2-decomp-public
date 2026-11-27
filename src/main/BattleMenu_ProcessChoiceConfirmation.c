#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 lo : 8;
    u32 choiceTypeIndex : 7;
    u32 choiceInputActive : 1;
    u32 nib : 4;
    u32 x20 : 8;
    u32 publishChoiceResultOnClose : 1;
    u32 fB : 1;
    u32 recreateHostOnDestroy : 1;
    u32 fD : 1;
} BattleMenuChoiceHostControlBits;

typedef struct {
    u32 choiceTypeIndex : 6;
    u32 rest : 26;
} BattleMenuChoiceTypeWordView;

typedef struct {
    u32 battleSlot;
    u32 choiceControlFlags;
    u32 choiceArgument;
    u32 a40c;
    BattleMenuChoiceTypeWordView a410;
} BattleMenuNextChoiceConfigurationView;

typedef struct {
    u16 abilityId;
    u16 abilityEntryIndex;
    u32 c;
} BattleMenuAbilityChoiceRowView;

typedef struct {
    u8 p0[0x7c];
    u32 unit;
    u32 battleSlot;
    u32 choiceWindowId;
    u8 p1[0x598 - 0x88];
    BattleMenuNextChoiceConfigurationView nextChoiceConfiguration;
    u32 choiceControlFlags;
    u32 choiceArgument;
    u32 f5b4;
    u32 f5b8;
    u8 f5bc;
    u8 p2[3];
    u32 f5c0;
    BattleMenuAbilityChoiceRowView t[8];
    u8 p3[0x7e0 - 0x5c4 - 64];
    BattleMenuChoiceHostControlBits choiceHostControl;
} BattleMenuChoiceConfirmationHostView;

typedef struct {
    u16 abilityId;
    u16 abilityEntryIndex;
    u32 rootAbilityId;
} BattleMenuRetainedAbilityChoiceView;

extern BattleMenuRetainedAbilityChoiceView gBattleMenuRetainedChoiceState;
extern u32 gBattleMenuCurrentTextRequestEnabled;
extern s32 Obj_GetSelectedItemById(u32 objectId);
extern void Obj_ClearCurrentById(u32 objectId);
extern void UiTextPanel_HideById(s32 panelId);
extern void UiWindow_SetCurrentTextRequestEnabled(u32 textEnabled);
extern void HelpWindow_RequestClose(void);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void MsgGroup_Unload(s32 messageGroupId);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u8 *AbilityData_GetRecord(u32 abilityId);
extern s32 BattleMenu_MapAbilityKindToChoiceType(s32 abilityKind);

void BattleMenu_ProcessChoiceConfirmation(BattleMenuChoiceConfirmationHostView *choiceHost)
{
    s32 selectedChoiceValue = Obj_GetSelectedItemById(choiceHost->choiceWindowId);
    BattleMenuNextChoiceConfigurationView *nextChoiceConfiguration = &choiceHost->nextChoiceConfiguration;
    switch (choiceHost->choiceHostControl.choiceTypeIndex) {
    case 0:
        if (selectedChoiceValue == 3) {
            choiceHost->choiceHostControl.publishChoiceResultOnClose = 0;
            choiceHost->choiceHostControl.recreateHostOnDestroy = 1;
            *(u32 *)&nextChoiceConfiguration->a410 = 0;
            nextChoiceConfiguration->a410.choiceTypeIndex = 1;
            nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
            nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
            nextChoiceConfiguration->choiceArgument = 0;
            UiTextPanel_HideById(0x20);
        } else {
            choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
            choiceHost->f5b8 = 0;
            switch (selectedChoiceValue) {
            case 4:
                choiceHost->f5b4 = 0x10000004;
                break;
            case 2:
                choiceHost->f5b4 = 0x10000003;
                break;
            case 1:
                choiceHost->f5b4 = choiceHost->choiceHostControl.fB ? 0x10000006 : 0x10000005;
                choiceHost->f5b8 = choiceHost->choiceHostControl.nib;
                break;
            }
            MsgGroup_Unload(0x2f);
            MsgGroup_Unload(0x1e);
            MsgGroup_Unload(0x1f);
            UiTextPanel_HideById(0x10);
            UiTextPanel_HideById(0x20);
            HelpWindow_RequestClose();
        }
        break;
    case 1:
        if (selectedChoiceValue == 5) {
            choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
            choiceHost->f5b4 = 0x31f;
            choiceHost->f5b8 = 0;
            UiTextPanel_HideById(0x10);
            UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
            HelpWindow_RequestClose();
        } else {
            choiceHost->choiceHostControl.publishChoiceResultOnClose = 0;
            choiceHost->choiceHostControl.recreateHostOnDestroy = 1;
            *(u32 *)&nextChoiceConfiguration->a410 = 0;
            nextChoiceConfiguration->a410.choiceTypeIndex = 2;
            nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
            nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
            nextChoiceConfiguration->choiceArgument = 0;
            switch (selectedChoiceValue) {
            case 6: nextChoiceConfiguration->choiceArgument = Unit_GetProperty(choiceHost->unit, 10); break;
            case 7: nextChoiceConfiguration->choiceArgument = Unit_GetProperty(choiceHost->unit, 11); break;
            case 8: nextChoiceConfiguration->choiceArgument = 0x56; break;
            case 9: nextChoiceConfiguration->choiceArgument = 0x58; break;
            }
        }
        break;
    case 2:
    case 5:
    case 6:
    case 10: {
        BattleMenuAbilityChoiceRowView *selectedAbilityRow = &choiceHost->t[selectedChoiceValue - 10];
        u8 *abilityRecord = AbilityData_GetRecord(selectedAbilityRow->abilityId);
        s32 mappedChoiceTypeIndex = BattleMenu_MapAbilityKindToChoiceType(abilityRecord[0xf]);
        if (mappedChoiceTypeIndex >= 0) {
            choiceHost->choiceHostControl.publishChoiceResultOnClose = 0;
            choiceHost->choiceHostControl.recreateHostOnDestroy = 1;
            *(u32 *)&nextChoiceConfiguration->a410 = 0;
            nextChoiceConfiguration->a410.choiceTypeIndex = mappedChoiceTypeIndex;
            nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
            nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
            nextChoiceConfiguration->choiceArgument = 0;
        } else {
            choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
            choiceHost->f5b4 = selectedAbilityRow->abilityId;
            choiceHost->f5b8 = selectedAbilityRow->abilityEntryIndex;
            choiceHost->f5bc = abilityRecord[0xf];
            if (choiceHost->choiceHostControl.choiceTypeIndex != 5 && choiceHost->choiceHostControl.choiceTypeIndex != 6) {
            } else {
                choiceHost->f5bc = 9;
            }
            UiTextPanel_HideById(0x10);
            UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
            HelpWindow_RequestClose();
        }
        if (choiceHost->choiceHostControl.choiceTypeIndex != 6) {
            gBattleMenuRetainedChoiceState.abilityId = selectedAbilityRow->abilityId;
            gBattleMenuRetainedChoiceState.abilityEntryIndex = selectedAbilityRow->abilityEntryIndex;
        }
        if (choiceHost->choiceHostControl.choiceTypeIndex == 2) {
            gBattleMenuRetainedChoiceState.rootAbilityId = selectedAbilityRow->abilityId;
        }
        break;
    }
    case 3:
        choiceHost->choiceHostControl.publishChoiceResultOnClose = 0;
        choiceHost->choiceHostControl.recreateHostOnDestroy = 1;
        *(u32 *)&nextChoiceConfiguration->a410 = 0;
        nextChoiceConfiguration->a410.choiceTypeIndex = 4;
        nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
        nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
        nextChoiceConfiguration->choiceArgument = selectedChoiceValue - 10;
        break;
    case 4:
        choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
        choiceHost->f5b4 = gBattleMenuRetainedChoiceState.abilityId;
        choiceHost->f5b8 = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        *(u16 *)&choiceHost->f5c0 = *(u16 *)((u8 *)choiceHost + 0x5c4 + (selectedChoiceValue - 10) * 2);
        choiceHost->f5bc = 6;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    case 8:
        choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
        choiceHost->f5b4 = gBattleMenuRetainedChoiceState.abilityId;
        choiceHost->f5b8 = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        *(u8 *)&choiceHost->f5c0 = selectedChoiceValue - 10;
        choiceHost->f5bc = 3;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    case 9:
        choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
        choiceHost->f5b4 = gBattleMenuRetainedChoiceState.abilityId;
        choiceHost->f5b8 = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        choiceHost->f5c0 = *(u32 *)((u8 *)choiceHost + 0x5c4 + (selectedChoiceValue - 10) * 4);
        choiceHost->f5bc = 7;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        UiWindow_RequestDefaultNumericWindowClose();
        HelpWindow_RequestClose();
        break;
    case 7: {
        BattleMenuAbilityChoiceRowView *uniqueAbilityRow = &choiceHost->t[selectedChoiceValue - 10];
        choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
        choiceHost->f5b4 = uniqueAbilityRow->abilityId;
        choiceHost->f5b8 = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        choiceHost->f5bc = 2;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    case 11: {
        u32 selectedUnit = *(u32 *)((u8 *)choiceHost + 0x5c4 + (selectedChoiceValue - 10) * 4);
        choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
        choiceHost->f5b4 = gBattleMenuRetainedChoiceState.abilityId;
        choiceHost->f5b8 = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        choiceHost->f5c0 = selectedUnit;
        choiceHost->f5bc = 1;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    case 12: {
        BattleMenuAbilityChoiceRowView *alternateUnitAbilityRow = &choiceHost->t[selectedChoiceValue - 10];
        choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
        choiceHost->f5b4 = alternateUnitAbilityRow->abilityId;
        choiceHost->f5b8 = alternateUnitAbilityRow->abilityEntryIndex;
        choiceHost->f5c0 = choiceHost->choiceArgument;
        choiceHost->f5bc = 10;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    }
    Obj_ClearCurrentById(choiceHost->choiceWindowId);
}
