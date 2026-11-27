#include "types.h"

typedef struct {
    u32 lo : 8;
    u32 choiceTypeIndex : 7;
    u32 choiceInputActive : 1;
    u32 nib : 4;
    u32 n20 : 4;
    u32 n24 : 4;
    u32 publishChoiceResultOnClose : 1;
    u32 fB : 1;
    u32 recreateHostOnDestroy : 1;
    u32 fD : 1;
} W;

typedef struct {
    u32 helpTransitionState : 8;
    u32 rest : 24;
} W2;

typedef struct {
    u32 choiceTypeIndex : 6;
    u32 rest : 26;
} Ty;

typedef struct {
    u32 battleSlot;
    u32 choiceControlFlags;
    u32 choiceArgument;
    u16 secondaryResourceBudget;
    u16 primaryResourceBudget;
    Ty a410;
} R;

typedef struct {
    u32 a, b, c, d;
} V4;

typedef struct {
    u8 p0[0x78];
    u32 f78;
    u32 unit;
    u32 battleSlot;
    s32 choiceWindowId;
    u8 p1[0x598 - 0x88];
    R nextChoiceConfiguration;
    u32 choiceControlFlags;
    u32 choiceArgument;
    V4 choiceResult;
    u8 p3[0x7c4 - 0x5c4];
    V4 disabledChoiceBits;
    u8 firstMessageGroupLoadId;
    u8 secondMessageGroupLoadId;
    u8 thirdMessageGroupLoadId;
    u8 p4;
    u16 cachedHelpMessageId;
    u16 secondaryResourceBudget;
    u16 primaryResourceBudget;
    u16 choiceCount;
    W w;
    W2 w2;
} S;

typedef struct {
    u32 battleSlot;
    u32 choiceControlFlags;
    u32 choiceArgument;
    u16 secondaryResourceBudget;
    u16 primaryResourceBudget;
    u32 choiceTypeIndex : 6;
    u32 resetChoiceState : 1;
    u32 b7 : 1;
    u32 rememberedChoiceValue : 8;
    u32 rememberedChoiceDisplayRow : 8;
    u32 n1 : 4;
    u32 n2 : 4;
} Q;

typedef struct {
    u32 a, b, c, d;
    u32 lo : 8;
    u32 rememberedChoiceValue : 8;
    u32 rememberedChoiceDisplayRow : 8;
    u32 hi : 8;
} G;

typedef struct {
    u16 choiceValue;
    u16 pad;
} E;

typedef struct {
    u8 displayRow;
    u8 pad[3];
} E2;

extern u32 gBattleMenuChoiceHost;
extern E gBattleMenuFirstRememberedChoiceValue[];
extern E2 gBattleMenuFirstRememberedChoiceDisplayRow[];
extern V4 gBattleMenuChoiceResult;
extern G gBattleMenuChoiceConfiguration;
extern void BattleMenu_ResetChoiceState(void);
extern void BattleMenu_CreateCurrentChoiceList(S *s, u32 a);
extern void UiObj_SendReadyMessage(S *s, s32 a, s32 b);
extern void UiObj_SetRect(S *s, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ShowTree(S *s);
extern s32 Stub_ReturnZero(S *s, s32 a);
extern void UiObj_SendControlEvent(S *s, u32 a, s32 b);
extern void UiObj_RequestDestroy(S *s);
extern void BattleMenu_CreateChoiceHost(R *r);
extern u32 BattleSlot_GetProperty(u32 a, u32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Obj_RequestOpenById(s32 h);
extern s32 MsgGroup_GetLoadState(u32 a);
extern s32 Obj_IsCurrentById(s32 h);
extern void Obj_ClearCurrentById(s32 h);
extern void Obj_SetCurrentById(s32 h);
extern s32 Obj_GetSelectedItemById(s32 h);
extern s32 Obj_GetChoiceIndexById(s32 h);
extern u32 Obj_GetChoiceDisplayRowById(s32 h, s32 a);
extern void Obj_RequestCloseById(s32 h);
extern s32 Obj_GetStateById(s32 h);
extern void Obj_DestroyById(s32 *h);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern s32 UiTextPanel_GetStateById(s32 a);
extern s32 UiTextPanel_GetTouchStateById(s32 a);
extern void UiTextPanel_SetNormalBrightnessById(s32 a, s32 b);
extern u32 Pad_GetPressed(void);
extern void Sound_PlayMenuEffect(s32 a);
extern void BattleMenu_UpdateSelectedChoiceText(S *s);
extern u32 BattleMenu_GetSelectedChoiceHelpMessageId(S *s);
extern u32 BattleMenu_ToggleOrUpdateHelpWindow(S *s, s32 a);
extern s32 BattleMenu_ProcessRootChoiceExit(S *s);
extern s32 BattleMenu_ProcessChoiceCancelRequest(S *s);
extern void BattleMenu_ProcessChoiceConfirmation(S *s);
extern void EventScript_SetBattleMenuHelpResumeFlag(s32 a);
extern s32 EventScript_GetBattleMenuHelpResumeFlag(void);

#pragma opt_propagation off
s32 BattleMenu_HandleChoiceHostMessage(S *host, u32 *msg)
{
    s32 messageId = msg[0];
    switch (messageId) {
    case 1: {
        Q *initializationParameters = (Q *)msg[1];
        u32 battleSlot;
        gBattleMenuChoiceHost = (u32)host;
        battleSlot = initializationParameters->battleSlot;
        host->battleSlot = battleSlot;
        host->unit = BattleSlot_GetProperty(battleSlot, 0x4a);
        host->w.choiceTypeIndex = initializationParameters->choiceTypeIndex;
        host->choiceControlFlags = initializationParameters->choiceControlFlags;
        host->choiceArgument = initializationParameters->choiceArgument;
        host->w.publishChoiceResultOnClose = 0;
        host->w.choiceInputActive = 0;
        host->w.recreateHostOnDestroy = 0;
        host->w.n20 = initializationParameters->n1;
        host->w.n24 = initializationParameters->n2;
        host->choiceWindowId = -1;
        host->w2.helpTransitionState = 0;
        host->cachedHelpMessageId = 0xffff;
        host->firstMessageGroupLoadId = 0xff;
        host->secondMessageGroupLoadId = 0xff;
        host->secondaryResourceBudget = initializationParameters->secondaryResourceBudget;
        host->primaryResourceBudget = initializationParameters->primaryResourceBudget;
        MI_CpuFill8(&host->choiceResult, 0, 0x10);
        MI_CpuFill8(&host->nextChoiceConfiguration, 0, 0x14);
        MI_CpuFill8(&host->disabledChoiceBits, 0, 0x10);
        host->nextChoiceConfiguration.secondaryResourceBudget = host->secondaryResourceBudget;
        host->nextChoiceConfiguration.primaryResourceBudget = host->primaryResourceBudget;
        if (initializationParameters->resetChoiceState) {
            BattleMenu_ResetChoiceState();
        }
        if (initializationParameters->rememberedChoiceValue != 0 && initializationParameters->choiceTypeIndex != 11 && initializationParameters->choiceTypeIndex != 12) {
            gBattleMenuFirstRememberedChoiceValue[initializationParameters->choiceTypeIndex].choiceValue = initializationParameters->rememberedChoiceValue;
            gBattleMenuFirstRememberedChoiceDisplayRow[initializationParameters->choiceTypeIndex].displayRow = initializationParameters->rememberedChoiceDisplayRow;
        }
        gBattleMenuChoiceResult = host->choiceResult;
        BattleMenu_CreateCurrentChoiceList(host, initializationParameters->b7);
        if (host->firstMessageGroupLoadId == 0xff) {
            UiObj_SendReadyMessage(host, 0, 0);
        }
        UiObj_SetRect(host, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(host);
        break;
    }
    case 7:
        Obj_RequestOpenById(host->choiceWindowId);
        host->firstMessageGroupLoadId = 0xff;
        host->secondMessageGroupLoadId = 0xff;
        host->thirdMessageGroupLoadId = 0xff;
        break;
    case 13:
        switch (msg[1]) {
        case 0x8000:
            BattleMenu_UpdateSelectedChoiceText(host);
            if (UiTextPanel_GetStateById(0x10) == 4) {
                s32 helpMessageAvailable;
                helpMessageAvailable = BattleMenu_GetSelectedChoiceHelpMessageId(host) == 0xffff ? 0 : (helpMessageAvailable = 0, 1);
                UiTextPanel_SetNormalBrightnessById(0x10, helpMessageAvailable);
            }
        case 0x8003:
            break;
        default:
            goto end;
        }
        host->w2.helpTransitionState = BattleMenu_ToggleOrUpdateHelpWindow(host, msg[1] == 0x8000);
        if (host->w2.helpTransitionState != 0) {
            if (Obj_IsCurrentById(host->choiceWindowId) != 0) {
                Obj_ClearCurrentById(host->choiceWindowId);
            }
        }
        goto end;
    case 8:
        if (host->firstMessageGroupLoadId != 0xff && MsgGroup_GetLoadState(host->firstMessageGroupLoadId) != 2) goto end;
        if (host->secondMessageGroupLoadId != 0xff && MsgGroup_GetLoadState(host->secondMessageGroupLoadId) != 2) goto end;
        if (host->thirdMessageGroupLoadId != 0xff && MsgGroup_GetLoadState(host->thirdMessageGroupLoadId) != 2) goto end;
        if (host->firstMessageGroupLoadId != 0xff || host->secondMessageGroupLoadId != 0xff || host->thirdMessageGroupLoadId != 0xff) {
            UiObj_SendReadyMessage(host, 0, 0);
        }
        if (host->w2.helpTransitionState != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                host->w2.helpTransitionState = 0;
            }
            if (host->w2.helpTransitionState == 0) {
                if (Obj_IsCurrentById(host->choiceWindowId) == 0) {
                    Obj_SetCurrentById(host->choiceWindowId);
                }
            }
            goto end;
        }
        if (host->w.choiceInputActive != 0) {
            if ((Pad_GetPressed() & 0x800) || UiTextPanel_GetTouchStateById(0x10) == 3) {
                u32 helpTransitionState;
                Sound_PlayMenuEffect(8);
                BattleMenu_UpdateSelectedChoiceText(host);
                UiObj_SendControlEvent(host, 0x8003, Obj_GetSelectedItemById(host->choiceWindowId));
                helpTransitionState = host->w2.helpTransitionState;
                if (helpTransitionState == 6) {
                    EventScript_SetBattleMenuHelpResumeFlag(0);
                } else if (helpTransitionState == 3) {
                    EventScript_SetBattleMenuHelpResumeFlag(1);
                }
                goto end;
            }
        }
        if (host->w.choiceInputActive != 0) {
            if ((Pad_GetPressed() & 0x400) || UiTextPanel_GetTouchStateById(0x20) == 3) {
                if ((host->choiceControlFlags & 1) != 0) {
                    if (BattleMenu_ProcessRootChoiceExit(host) != 0) goto fe34;
                    goto next;
                } else {
                    Sound_PlayMenuEffect(10);
                }
            }
        }
    next:
        switch (Obj_GetStateById(host->choiceWindowId)) {
        case 7:
            if (host->choiceCount == 0) {
                Sound_PlayMenuEffect(10);
            } else {
                Sound_PlayMenuEffect(1);
                BattleMenu_ProcessChoiceConfirmation(host);
                gBattleMenuFirstRememberedChoiceValue[host->w.choiceTypeIndex].choiceValue = Obj_GetSelectedItemById(host->choiceWindowId);
                gBattleMenuFirstRememberedChoiceDisplayRow[host->w.choiceTypeIndex].displayRow = Obj_GetChoiceDisplayRowById(host->choiceWindowId, Obj_GetChoiceIndexById(host->choiceWindowId));
                Obj_RequestCloseById(host->choiceWindowId);
                host->w.choiceInputActive = 0;
            }
            break;
        case 8:
            Sound_PlayMenuEffect(10);
            break;
        case 9:
            if (BattleMenu_ProcessChoiceCancelRequest(host) != 0) {
            fe34:
                Sound_PlayMenuEffect(4);
                gBattleMenuFirstRememberedChoiceValue[host->w.choiceTypeIndex].choiceValue = 0;
                gBattleMenuFirstRememberedChoiceDisplayRow[host->w.choiceTypeIndex].displayRow = 0;
                Obj_RequestCloseById(host->choiceWindowId);
                host->w.choiceInputActive = 0;
            }
            break;
        case 10:
        case 11:
            if (host->choiceCount != 0) {
                UiObj_SendControlEvent(host, 0x8000, Obj_GetSelectedItemById(host->choiceWindowId));
            }
            break;
        case 2:
            if (EventScript_GetBattleMenuHelpResumeFlag() != 0) {
                if (HelpWindow_IsClosed() != 0) {
                    u32 helpTransitionState;
                    BattleMenu_UpdateSelectedChoiceText(host);
                    UiObj_SendControlEvent(host, 0x8003, Obj_GetSelectedItemById(host->choiceWindowId));
                    helpTransitionState = host->w2.helpTransitionState;
                    if (helpTransitionState == 6) {
                        EventScript_SetBattleMenuHelpResumeFlag(0);
                    } else if (helpTransitionState == 3) {
                        EventScript_SetBattleMenuHelpResumeFlag(1);
                    }
                } else {
                    UiObj_SendControlEvent(host, 0x8000, Obj_GetSelectedItemById(host->choiceWindowId));
                }
            } else {
                UiObj_SendControlEvent(host, 0x8000, Obj_GetSelectedItemById(host->choiceWindowId));
            }
            host->w.choiceInputActive = 1;
            break;
        case 5:
            Obj_DestroyById(&host->choiceWindowId);
            break;
        case 6:
            if (host->w.publishChoiceResultOnClose != 0) {
                gBattleMenuChoiceResult = host->choiceResult;
            }
            gBattleMenuChoiceConfiguration.rememberedChoiceValue = gBattleMenuFirstRememberedChoiceValue[host->w.choiceTypeIndex].choiceValue;
            gBattleMenuChoiceConfiguration.rememberedChoiceDisplayRow = gBattleMenuFirstRememberedChoiceDisplayRow[host->w.choiceTypeIndex].displayRow;
            UiObj_RequestDestroy(host);
            if (host != 0) {
                host->f78 |= 0x80;
            }
            break;
        }
        goto end;
    case 2:
        gBattleMenuChoiceHost = 0;
        if (host->w.recreateHostOnDestroy != 0) {
            BattleMenu_CreateChoiceHost(&host->nextChoiceConfiguration);
        }
        goto end;
    default:
        return Stub_ReturnZero(host, 0);
    }
end:
    return 0;
}
