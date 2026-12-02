#include "auction_sub_state.h"
#include "obj_window.h"

extern AuctionSubState *gAuctionSub;
#include "save_data.h"
extern SaveAuctionState *Auction_GetSavedState(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void Msg_GetString(u32, void *, void *);
extern void *Obj_CreateListWindow(void *, void *);
extern s32 AuctionSub_UpdateChoiceHelpState(void);
extern s32 SaveData_GetFlag(u32);
extern void Obj_DisableChoiceById(void *, u32);
extern void Obj_RequestOpenById(void *);

void *AuctionSub_CreateThreeChoiceWindow(u32 initialChoice)
{
    ObjListWindowCreateInfo listConfig;
    ObjListWindowRowData *rowInputs;
    AuctionSubState *auctionSub;
    void *listWindow;
    s32 r;

    auctionSub = gAuctionSub;
    rowInputs = (ObjListWindowRowData *)auctionSub->choiceListData;
    Auction_GetSavedState();
    MI_CpuFill8(&listConfig, 0, 0x4c);
    listConfig.secondaryTitleSelector = 0;
    listConfig.listLayoutMode = 0;
    listConfig.widthMode = 1;
    listConfig.transitionMode = 2;
    listConfig.placementCornerMode = 3;
    listConfig.frameStyle = 0;
    listConfig.xOffsetPixels = 0;
    listConfig.yOffsetPixels = -6;
    listConfig.visibleRowCount = 0;
    listConfig.initialChoice = initialChoice;
    listConfig.primaryTitleSelector = 0xb;
    listConfig.minimumWidthPixels = 0x48;
    listConfig.flagsWord |= 8;
    MI_CpuFill8(rowInputs, 0, 0x510);
    Msg_GetString(0x3e84, &rowInputs->primaryTexts[listConfig.visibleRowCount], &rowInputs->unk_404);
    listConfig.visibleRowCount++;
    Msg_GetString(0x3e85, &rowInputs->primaryTexts[listConfig.visibleRowCount], &rowInputs->unk_404);
    listConfig.visibleRowCount++;
    Msg_GetString(0x3e86, &rowInputs->primaryTexts[listConfig.visibleRowCount], &rowInputs->unk_404);
    listConfig.visibleRowCount++;
    rowInputs->rowCount = listConfig.visibleRowCount;
    listWindow = Obj_CreateListWindow(&listConfig, rowInputs);
    r = AuctionSub_UpdateChoiceHelpState();
    if (SaveData_GetFlag(0x4a) == 0) {
        Obj_DisableChoiceById(listWindow, 1);
        Obj_DisableChoiceById(listWindow, 2);
    }
    if (r != 0) {
        Obj_DisableChoiceById(listWindow, 0);
    }
    Obj_RequestOpenById(listWindow);
    return listWindow;
}
