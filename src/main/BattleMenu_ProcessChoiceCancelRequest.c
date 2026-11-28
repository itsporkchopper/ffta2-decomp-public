#include "types.h"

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
} BattleMenuCancelHostControlBits;

typedef struct {
    u32 choiceTypeIndex : 6;
    u32 rest : 26;
} BattleMenuCancelChoiceTypeWordView;

typedef struct {
    u32 battleSlot;
    u32 choiceControlFlags;
    u32 choiceArgument;
    u32 a40c;
    BattleMenuCancelChoiceTypeWordView choiceTypeWord;
} BattleMenuCancelNextChoiceConfigurationView;

typedef struct {
    u16 a;
    u16 b;
    u32 c;
} T;

typedef struct {
    u8 p0[0x7c];
    u32 unit;
    u32 battleSlot;
    u32 choiceWindowId;
    u8 p1[0x598 - 0x88];
    BattleMenuCancelNextChoiceConfigurationView nextChoiceConfiguration;
    u32 choiceControlFlags;
    u32 choiceArgument;
    u32 choiceResultCode;
    u32 choiceResultArgument;
    u8 f5bc;
    u8 p2[3];
    u32 f5c0;
    T t[8];
    u8 p3[0x7e0 - 0x5c4 - 64];
    BattleMenuCancelHostControlBits choiceHostControl;
} BattleMenuCancelHostPrefixView;

typedef struct {
    u16 a;
    u16 b;
    u32 c;
} D;

extern u32 gBattleMenuCurrentTextRequestEnabled;
extern struct { u16 a; u16 b; u16 c; } gBattleMenuFirstRememberedChoiceValue;
extern u32 Obj_GetLastChoiceKeyMaskById(u32 windowId);
extern void Obj_ClearCurrentById(u32 windowId);
extern void MsgGroup_Unload(s32 messageGroupId);
extern void Sound_PlayMenuEffect(s32 soundId);
extern void UiWindow_AdvanceCurrentTextRequest(void);
extern void UiTextPanel_HideById(s32 panelId);
extern void UiWindow_SetCurrentTextRequestEnabled(u32 textEnabled);
extern void HelpWindow_RequestClose(void);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);

s32 BattleMenu_ProcessChoiceCancelRequest(BattleMenuCancelHostPrefixView *choiceHost)
{
    u32 alternateCancelRequested = 0;
    BattleMenuCancelNextChoiceConfigurationView *nextChoiceConfiguration = &choiceHost->nextChoiceConfiguration;
    if (Obj_GetLastChoiceKeyMaskById(choiceHost->choiceWindowId) & 0x100) {
        alternateCancelRequested = 1;
        goto L1c8;
    }
    switch (choiceHost->choiceHostControl.choiceTypeIndex) {
    case 0:
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
    case 6:
    case 11:
    case 12:
    L1c8:
        if ((choiceHost->choiceControlFlags & 4) == 0) {
            Sound_PlayMenuEffect(10);
            return 0;
        }
        if (alternateCancelRequested != 0) {
            MsgGroup_Unload(0x2f);
            MsgGroup_Unload(0x1e);
            MsgGroup_Unload(0x1f);
            gBattleMenuCurrentTextRequestEnabled = 0;
        }
        Obj_ClearCurrentById(choiceHost->choiceWindowId);
        choiceHost->choiceHostControl.publishChoiceResultOnClose = 1;
        choiceHost->choiceResultArgument = 0;
        choiceHost->choiceResultCode = (Obj_GetLastChoiceKeyMaskById(choiceHost->choiceWindowId) & 0x100) ? 0x10000002 : 0x10000001;
        UiWindow_RequestDefaultNumericWindowClose();
        UiTextPanel_HideById(0x10);
        UiTextPanel_HideById(0x20);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        return 1;
    case 1:
    case 2:
    case 4:
        *(u32 *)&nextChoiceConfiguration->choiceTypeWord = alternateCancelRequested;
        nextChoiceConfiguration->choiceTypeWord.choiceTypeIndex = choiceHost->choiceHostControl.choiceTypeIndex - 1;
        nextChoiceConfiguration->choiceArgument = alternateCancelRequested;
        if (choiceHost->choiceHostControl.choiceTypeIndex == 1) {
            UiWindow_AdvanceCurrentTextRequest();
        }
        break;
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
        *(u32 *)&nextChoiceConfiguration->choiceTypeWord = alternateCancelRequested;
        nextChoiceConfiguration->choiceTypeWord.choiceTypeIndex = 2;
        nextChoiceConfiguration->choiceArgument = alternateCancelRequested;
        switch (gBattleMenuFirstRememberedChoiceValue.c) {
        case 6: nextChoiceConfiguration->choiceArgument = Unit_GetProperty(choiceHost->unit, 10); break;
        case 7: nextChoiceConfiguration->choiceArgument = Unit_GetProperty(choiceHost->unit, 11); break;
        case 8: nextChoiceConfiguration->choiceArgument = 0x56; break;
        case 9: nextChoiceConfiguration->choiceArgument = 0x58; break;
        }
        UiWindow_RequestDefaultNumericWindowClose();
        break;
    }
    choiceHost->choiceHostControl.publishChoiceResultOnClose = 0;
    choiceHost->choiceHostControl.recreateHostOnDestroy = 1;
    nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
    nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
    Obj_ClearCurrentById(choiceHost->choiceWindowId);
    return 1;
}
