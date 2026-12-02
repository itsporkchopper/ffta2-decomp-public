#include "obj_window.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 SaveData_GetFlag(u32 flagIndex);
extern u32 Msg_GetString(u32 messageId, u32 textAddressOut, void *out2);
extern u32 Obj_CreateListWindow(void *config, void *listData);
extern void Obj_DisableChoiceById(u32 objectId, u32 i);
extern void Obj_RequestOpenById(u32 objectId);

void Shop_CreateMainChoiceWindow(u32 *windowIdOut, u32 initialChoice)
{
    ObjListWindowCreateInfo windowConfig;
    ObjListWindowRowData choiceListData;

    MI_CpuFill8(&windowConfig, 0, 0x4c);
    windowConfig.secondaryTitleSelector = 0;
    windowConfig.widthMode = 1;
    windowConfig.transitionMode = 2;
    windowConfig.placementCornerMode = 2;
    windowConfig.xOffsetPixels = 0;
    windowConfig.yOffsetPixels = -6;
    windowConfig.initialChoice = initialChoice;
    windowConfig.visibleRowCount = 3;
    windowConfig.primaryTitleSelector = 10;
    windowConfig.minimumWidthPixels = 0x48;
    if (SaveData_GetFlag(0x4c) == 1) {
        if (SaveData_GetFlag(0x30) == 0) {
            windowConfig.flagsWord |= 8;
        }
    }
    MI_CpuFill8(&choiceListData, 0, 0x510);
    choiceListData.rowCount = 3;
    choiceListData.primaryTexts[0] = Msg_GetString(0x5e2b, 0, &choiceListData.unk_404);
    choiceListData.primaryTexts[1] = Msg_GetString(0x5e2c, 0, &choiceListData.unk_404);
    choiceListData.primaryTexts[2] = Msg_GetString(0x5e2d, 0, &choiceListData.unk_404);
    if (SaveData_GetFlag(0x4c) == 1) {
        windowConfig.visibleRowCount = 5;
        choiceListData.rowCount = 5;
        choiceListData.primaryTexts[3] = Msg_GetString(0x5e2e, 0, &choiceListData.unk_404);
        choiceListData.primaryTexts[4] = Msg_GetString(0x5e2f, 0, &choiceListData.unk_404);
    }
    *windowIdOut = Obj_CreateListWindow(&windowConfig, &choiceListData);
    if (SaveData_GetFlag(0x4c) == 1 && SaveData_GetFlag(0x30) == 0) {
        Obj_DisableChoiceById(*windowIdOut, 0);
        Obj_DisableChoiceById(*windowIdOut, 1);
        Obj_DisableChoiceById(*windowIdOut, 2);
        Obj_DisableChoiceById(*windowIdOut, 4);
    }
    Obj_RequestOpenById(*windowIdOut);
}
