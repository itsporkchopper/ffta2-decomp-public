#pragma opt_propagation off
#include "types.h"

typedef struct {
    s32 sizeMode;
    s32 verticalAnchorMode;
    s32 transitionMode;
    s32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u8 widthOperandPixels;
    u8 heightPixels;
    s32 titleSelector;
    s32 f1c;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} OptionsMenuMessageWindowParameters;

typedef struct { u16 h[4]; } OptionsMenuMessageRow;
typedef struct { OptionsMenuMessageRow rows[4]; } OptionsMenuMessageTable;

typedef struct {
    u8 choiceCount;
    u8 pad[3];
    s32 primaryRowTextPointers[128];
    s32 secondaryRowTextPointers[128];
    u8 rest[0x10c];
} OptionsMenuListDataView;

typedef struct {
    s32 listLayoutMode;
    s32 widthCalculationMode;
    s32 transitionMode;
    s32 anchorMode;
    s32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    s16 widthOperandPixels;
    u8 visibleRowCount;
    u8 initialChoiceIndex;
    s32 f1c;
    s32 primaryTitleSelector;
    s32 secondaryTitleSelector;
    s32 f28;
    s32 textRowLayoutMode;
    u8 primaryToSecondarySpacingPixels;
    u8 pad31;
    s16 secondaryGlyphCountFloor;
    u8 pad34[0x14];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
} OptionsMenuListWindowParameters;

typedef struct {
    s32 helpWindowId;
    s32 optionsWindowId;
    OptionsMenuMessageWindowParameters helpWindowParameters;
    OptionsMenuMessageTable optionMessageTable;
    u16 helpMessageIds[8];
    u8 helpMessageRecord[16];
    s32 optionValues[4];
    OptionsMenuListDataView listData;
    OptionsMenuListWindowParameters listWindowParameters;
} OptionsMenuWorkspace;

typedef struct {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
} F;

extern const OptionsMenuMessageTable gSystemOptionsMenuMessageTableStorage;
extern s32 Msg_MeasureMaxLineWidth(u32, s32);
extern s32 Msg_GetString(u32, s32, s32);
extern s32 Text_CountExpandedUnits(s32);
extern F *SaveData_GetMenuOptionFlags(void);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Obj_CreateListWindow(void *, void *);
extern void Obj_RequestOpenById(s32 id);
extern void Obj_SetCurrentById(s32);
extern void Msg_CopyRecord(u32, void *);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern s32 Obj_GetStateById(s32);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void Sound_PlayMenuEffect(s32);
extern void Obj_RequestCloseById(s32);
extern s32 Obj_GetChoiceIndexById(s32);
extern void Obj_ReplaceListRowTextById(s32, s32, s32, s32);
extern void Obj_ClearWindowTextById(s32);
extern void Obj_SetWindowTextById(s32, void *);
extern void UiTextPanel_HideById(s32);
extern void Obj_DestroyById(s32 *);

#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 System_RunOptionsMenu(u8 *taskContext)
{
    OptionsMenuWorkspace menuWorkspace;
    s32 mA;
    s32 mB;
    s32 *pB;
    s32 mC;
    u8 optionIndex;
    u32 valueOneMessageId;
    u32 optionLabelMessageId;
    s32 v;
    u8 *pbuf;
    s32 *primaryRowTextPointers;
    s32 *optionValues;
    s32 selectedOptionIndex;
    s32 touchFlags;
    s32 lastHelpOptionIndex;
    s32 listStatusCode;
    s32 d;
    u16 *optionLabelMessageBase;

    menuWorkspace.optionsWindowId = -1;
    menuWorkspace.helpWindowId = -1;
    mC = mB = mA = 0;
    menuWorkspace.optionMessageTable = gSystemOptionsMenuMessageTableStorage;
    optionIndex = 0;
    goto cond1;
body1:
    v = Msg_MeasureMaxLineWidth(*(u16 *)((u8 *)&menuWorkspace.optionMessageTable + optionIndex * 8), 0);
    if (v > mA) mA = v;
    valueOneMessageId = *(u16 *)((u8 *)&menuWorkspace.optionMessageTable.rows[0].h[1] + optionIndex * 8);
    v = Msg_MeasureMaxLineWidth(valueOneMessageId, 0);
    if (v > mB) mB = v;
    optionLabelMessageId = *(u16 *)((u8 *)&menuWorkspace.optionMessageTable.rows[0].h[2] + optionIndex * 8);
    v = Msg_MeasureMaxLineWidth(optionLabelMessageId, 0);
    if (v > mB) mB = v;
    v = Text_CountExpandedUnits(Msg_GetString(valueOneMessageId, 0, 0));
    if (v > mC) mC = v;
    v = Text_CountExpandedUnits(Msg_GetString(optionLabelMessageId, 0, 0));
    if (v > mC) mC = v;
    optionIndex = optionIndex + 1;
cond1:
    if (optionIndex < 4) goto body1;
    mA = mA + mB + 0x28;
    menuWorkspace.optionValues[0] = SaveData_GetMenuOptionFlags()->b0;
    menuWorkspace.optionValues[1] = SaveData_GetMenuOptionFlags()->b1;
    menuWorkspace.optionValues[2] = SaveData_GetMenuOptionFlags()->b2;
    menuWorkspace.optionValues[3] = SaveData_GetMenuOptionFlags()->b4;
    menuWorkspace.helpMessageIds[0] = 0x90b7;
    menuWorkspace.helpMessageIds[1] = 0x90b8;
    menuWorkspace.helpMessageIds[2] = 0x90ba;
    menuWorkspace.helpMessageIds[3] = 0x90b9;
    menuWorkspace.helpMessageIds[4] = 0x90bb;
    menuWorkspace.helpMessageIds[5] = 0x90bc;
    menuWorkspace.helpMessageIds[6] = 0x90e8;
    menuWorkspace.helpMessageIds[7] = 0x90e9;
    MI_CpuFill8(&menuWorkspace.listWindowParameters, 0, 0x4c);
    menuWorkspace.listWindowParameters.widthOperandPixels = mA;
    menuWorkspace.listWindowParameters.secondaryGlyphCountFloor = mC;
    menuWorkspace.listWindowParameters.secondaryTitleSelector = 0;
    menuWorkspace.listWindowParameters.transitionMode = 3;
    menuWorkspace.listWindowParameters.frameStyle = 1;
    menuWorkspace.listWindowParameters.visibleRowCount = 4;
    menuWorkspace.listWindowParameters.primaryToSecondarySpacingPixels = 0x10;
    menuWorkspace.listWindowParameters.widthCalculationMode = 0;
    menuWorkspace.listWindowParameters.textRowLayoutMode = 1;
    menuWorkspace.listWindowParameters.initialChoiceIndex = 0;
    menuWorkspace.listWindowParameters.primaryTitleSelector = 0xd;
    menuWorkspace.listWindowParameters.b4 = 1;
    menuWorkspace.listWindowParameters.xPlacementOperand = (0x100 - (u16)menuWorkspace.listWindowParameters.widthOperandPixels) / 2;
    menuWorkspace.listWindowParameters.yPlacementOperand = 0x18;
    MI_CpuFill8(&menuWorkspace.listData, 0, 0x510);
    menuWorkspace.listData.choiceCount = menuWorkspace.listWindowParameters.visibleRowCount;
    optionIndex = 0;
    optionLabelMessageBase = &menuWorkspace.optionMessageTable.rows[0].h[2];
    goto cond2;
body2:
    {
        s32 optionLabelText, optionValue;
        optionLabelText = Msg_GetString(*(u16 *)((u8 *)optionLabelMessageBase + optionIndex * 8), 0, 0);
        primaryRowTextPointers = menuWorkspace.listData.primaryRowTextPointers;
        mC = (s32)&menuWorkspace.optionMessageTable.rows[0].h[0];
        optionValues = menuWorkspace.optionValues;
        mA = (s32)menuWorkspace.listData.secondaryRowTextPointers;
        optionValue = optionValues[optionIndex];
        primaryRowTextPointers[optionIndex] = optionLabelText;
        ((s32 *)mA)[optionIndex] = Msg_GetString(*(u16 *)((u8 *)((u16 *)mC + optionIndex * 4) + optionValue * 2), 0, 0);
    }
    optionIndex = optionIndex + 1;
cond2:
    if (optionIndex < menuWorkspace.listData.choiceCount) goto body2;
    menuWorkspace.optionsWindowId = Obj_CreateListWindow(&menuWorkspace.listWindowParameters, &menuWorkspace.listData);
    Obj_RequestOpenById(menuWorkspace.optionsWindowId);
    Obj_SetCurrentById(menuWorkspace.optionsWindowId);
    Msg_CopyRecord(menuWorkspace.helpMessageIds[menuWorkspace.optionValues[0]], menuWorkspace.helpMessageRecord);
    MI_CpuFill8(&menuWorkspace.helpWindowParameters, 0, 0x24);
    menuWorkspace.helpWindowParameters.f1c = 1;
    menuWorkspace.helpWindowParameters.transitionMode = 1;
    menuWorkspace.helpWindowParameters.titleSelector = 0;
    menuWorkspace.helpWindowParameters.sizeMode = 0;
    menuWorkspace.helpWindowParameters.frameStyle = 0;
    menuWorkspace.helpWindowParameters.b3 = 1;
    menuWorkspace.helpWindowParameters.b0 = 1;
    menuWorkspace.helpWindowParameters.verticalAnchorMode = 2;
    menuWorkspace.helpWindowParameters.b1 = 1;
    menuWorkspace.helpWindowParameters.yPlacementOperand = -0x18;
    menuWorkspace.helpWindowParameters.widthOperandPixels = 0xfc;
    menuWorkspace.helpWindowParameters.xPlacementOperand = 2;
    menuWorkspace.helpWindowParameters.heightPixels = 0x28;
    menuWorkspace.helpWindowId = Obj_CreateMessageWindow(&menuWorkspace.helpWindowParameters, menuWorkspace.helpMessageRecord);
    Obj_RequestOpenById(menuWorkspace.helpWindowId);
    lastHelpOptionIndex = 0xfe;
    UiTextPanel_Show(0, 1, 0x23df, 0);
    optionValues = menuWorkspace.optionValues;
    for (;;) {
        listStatusCode = Obj_GetStateById(menuWorkspace.optionsWindowId);
        touchFlags = Touch_GetFlags();
        if (listStatusCode == 3 && (touchFlags & 2) != 0) {
            if (UiTextPanel_GetTouchStateById(1) == 3) {
                Sound_PlayMenuEffect(4);
                listStatusCode = 9;
            }
        }
        if (listStatusCode == 9) {
            Obj_RequestCloseById(menuWorkspace.optionsWindowId);
            Obj_RequestCloseById(menuWorkspace.helpWindowId);
            break;
        }
        selectedOptionIndex = Obj_GetChoiceIndexById(menuWorkspace.optionsWindowId);
        if (listStatusCode == 7 || (d = (s32)((u32)listStatusCode - 0xc), (u32)d <= 1)) {
            d = (s32)((u32)listStatusCode - 0xc);
            optionValues[selectedOptionIndex] = optionValues[selectedOptionIndex] ^ 1;
            if ((u32)d <= 1) Sound_PlayMenuEffect(1);
            Obj_ReplaceListRowTextById(menuWorkspace.optionsWindowId, selectedOptionIndex, Msg_GetString(*(u16 *)((u8 *)((&menuWorkspace.optionMessageTable.rows[0].h[0]) + selectedOptionIndex * 4) + optionValues[selectedOptionIndex] * 2), 0, 0), 1);
            lastHelpOptionIndex = 0xfe;
        }
        if (selectedOptionIndex == lastHelpOptionIndex && (u32)d > 1) goto skip;
        lastHelpOptionIndex = selectedOptionIndex;
        Obj_ClearWindowTextById(menuWorkspace.helpWindowId);
        Msg_CopyRecord(*(u16 *)((u8 *)&menuWorkspace.helpMessageIds[selectedOptionIndex * 2] + optionValues[selectedOptionIndex] * 2), menuWorkspace.helpMessageRecord);
        Obj_SetWindowTextById(menuWorkspace.helpWindowId, menuWorkspace.helpMessageRecord);
skip:
        (*(void (**)(s32))(taskContext + 0xc))(1);
    }
    UiTextPanel_HideById(1);
    SaveData_GetMenuOptionFlags()->b0 = menuWorkspace.optionValues[0];
    SaveData_GetMenuOptionFlags()->b1 = menuWorkspace.optionValues[1];
    SaveData_GetMenuOptionFlags()->b2 = menuWorkspace.optionValues[2];
    SaveData_GetMenuOptionFlags()->b4 = menuWorkspace.optionValues[3];
    for (;;) {
        if (Obj_GetStateById(menuWorkspace.optionsWindowId) == 5) {
            Obj_DestroyById(&menuWorkspace.optionsWindowId);
            break;
        }
        (*(void (**)(s32))(taskContext + 0xc))(1);
    }
    for (;;) {
        if (Obj_GetStateById(menuWorkspace.helpWindowId) == 5) {
            Obj_DestroyById(&menuWorkspace.helpWindowId);
            break;
        }
        (*(void (**)(s32))(taskContext + 0xc))(1);
    }
    return 0;
}
