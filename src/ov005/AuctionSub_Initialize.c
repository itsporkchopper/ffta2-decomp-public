#include "auction_sub_state.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
typedef struct { u32 x; void *resourceName; u8 a; u8 b; u8 c; u8 d; } UiDslLoadDescriptor;
typedef struct { u8 pad[0x10]; u8 *data; } FileEntryView;

AuctionSubState *gAuctionSub;
extern char gAuctionSubBetTimingGaugeBarTexturePath[];
extern u8 gAuctionSubBarTextureNameStorage[];
extern u8 gAuctionSubComFigureTextureNameStorage[];
extern u8 gAuctionSubFoundation4BitTextureNameStorage[];
extern u8 gAuctionSubFoundationTextureNameStorage[];
extern u8 gAuctionSubUiDslResourceNameStorage[];
extern u8 gAuctionSubHelpLayoutNameStorage[];
extern u32 gUiWindowSharedHelpLayoutResource;
#include "save_data.h"
extern u16 *Scene_GetPreviousState(void);
extern void MenuGraphics_ResetSubDisplay(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void AuctionSub_BeginBgResourceLoads(s32);
extern void Auction_RequestSharedDataTables(void);
extern void MenuGraphics_BeginResourceLoad(void *, u32, u32);
extern s32 MenuGraphics_FinishSpriteLoad(void *);
extern s32 MenuGraphics_FinishResourceLoad(void *);
extern void MenuGraphics_QueueSubObjTextures(void *);
extern void MenuGraphics_QueueSubObjPalette(void *);
extern s32 MenuGraphics_PollSpriteTextureTransfer(void *);
extern s32 MenuGraphics_PollPaletteTransfer(void *);
extern FileEntryView *FileEntry_OpenAndRead(void *, s32);
extern s32 FileEntry_GetSize(void *);
extern void AuctionSub_WaitForBgResourceLoads(void *);
extern s32 SystemData_PollLoads(void);
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_Close(void *);
extern s32 AuctionSub_RequestMemoryTextureAndPalette(void *, s32, u8 *, void *);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 SaveData_GetByteVariable(s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern u32 UiTexture_GetOrLoad(s32, void *, s32, s32);
extern void UiDsl_InitLoadDescriptor(void *);
extern u32 UiDsl_SubmitLoadDescriptor(void *);
extern u32 UiLayout_Load(void *, s32);
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void AuctionSub_LoadItemPreviewGraphics(void *);
extern void AuctionSub_RebuildDetailDisplay(s32, s32, s32);
extern void AuctionSub_QueueBgResourcesAndWait(void *);
extern void UiTextPanel_AcquireGroup(void);
extern void Mem_Free(void *);

#pragma opt_propagation off
void AuctionSub_Initialize(AuctionSubTaskView *task)
{
    AuctionSubState *auctionSub;
    u8 *fileData;
    FileEntryView *fileEntry;
    s32 fileSize;
    u8 paletteIndexOut[4];
    UiDslLoadDescriptor loadDescriptor;
    s32 i;
    u8 *foundationTextureName;

    if (*Scene_GetPreviousState() != 6) MenuGraphics_ResetSubDisplay();
    gAuctionSub = Mem_AllocFromHeap(6, 0x994, 3, 1);
    MI_CpuFill8(gAuctionSub, 0, 0x994);
    AuctionSub_BeginBgResourceLoads(6);
    Auction_RequestSharedDataTables();
    auctionSub = gAuctionSub;
    MI_CpuFill8(&auctionSub->sprites, 0, 0x28);
    auctionSub->sprites.textureOffset = -1;
    auctionSub->sprites.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gAuctionSub->sprites, 0x52, 2);
    auctionSub = gAuctionSub;
    MI_CpuFill8(&auctionSub->objPalette, 0, 0x24);
    auctionSub->objPalette.paletteOffset = -1;
    auctionSub->objPalette.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gAuctionSub->objPalette, 0x51, 2);
    for (;;) {
        if (MenuGraphics_FinishSpriteLoad(&gAuctionSub->sprites) && MenuGraphics_FinishResourceLoad(&gAuctionSub->objPalette)) break;
        task->yieldCallback(1);
    }
    MenuGraphics_QueueSubObjTextures(&gAuctionSub->sprites);
    MenuGraphics_QueueSubObjPalette(&gAuctionSub->objPalette);
    for (;;) {
        if (MenuGraphics_PollSpriteTextureTransfer(&gAuctionSub->sprites) && MenuGraphics_PollPaletteTransfer(&gAuctionSub->objPalette)) break;
        task->yieldCallback(1);
    }
    fileEntry = FileEntry_OpenAndRead(gAuctionSubBetTimingGaugeBarTexturePath, 6);
    fileData = fileEntry->data;
    fileSize = FileEntry_GetSize(fileEntry);
    AuctionSub_WaitForBgResourceLoads(task);
    for (;;) {
        if (SystemData_PollLoads() && FileEntry_AreAllDone()) break;
        task->yieldCallback(1);
    }
    FileEntry_Close(fileEntry);
    gAuctionSub->barTexture = AuctionSub_RequestMemoryTextureAndPalette(fileData, fileSize, paletteIndexOut, gAuctionSubBarTextureNameStorage);
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        task->yieldCallback(1);
    }
    gAuctionSub->messageWindowId = (void *)-1;
    gAuctionSub->assignmentGroupIndex = Auction_GetAssignmentGroupIndex(SaveData_GetByteVariable(0x16));
    UiTexture_GetOrLoad(0, gAuctionSubComFigureTextureNameStorage, 3, 0);
    UiTexture_GetOrLoad(0, gAuctionSubFoundation4BitTextureNameStorage, 3, 0);
    foundationTextureName = gAuctionSubFoundationTextureNameStorage;
    UiTexture_GetOrLoad(0, foundationTextureName, 3, 0);
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        task->yieldCallback(1);
    }
    UiDsl_InitLoadDescriptor(&loadDescriptor);
    loadDescriptor.resourceName = gAuctionSubUiDslResourceNameStorage;
    loadDescriptor.a = 1;
    loadDescriptor.b = 1;
    loadDescriptor.c = 3;
    loadDescriptor.d = 2;
    gAuctionSub->layoutResource = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gAuctionSubHelpLayoutNameStorage, 2);
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        task->yieldCallback(1);
    }
    Auction_GetSavedState();
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        i = 0;
        goto lc;
    lb:
        gAuctionSub->detailRowMarked[i] = 1;
        i++;
    lc:
        if (i < 5) goto lb;
    }
    AuctionSub_LoadItemPreviewGraphics(task);
    AuctionSub_RebuildDetailDisplay(gAuctionSub->detailMode, 1, 0);
    AuctionSub_QueueBgResourcesAndWait(task);
    UiTextPanel_AcquireGroup();
    Mem_Free(fileData);
}

// linker-alias: gAuctionSubBarTextureNameStorage gAuctionSubBetTimingGaugeBarTexturePath 0x24 .data
// linker-alias: gAuctionSubComFigureTextureNameStorage gAuctionSubBetTimingGaugeBarTexturePath 0x2c .data
// linker-alias: gAuctionSubFoundation4BitTextureNameStorage gAuctionSubBetTimingGaugeBarTexturePath 0x38 .data
// linker-alias: gAuctionSubFoundationTextureNameStorage gAuctionSubBetTimingGaugeBarTexturePath 0x4c .data
// linker-alias: gAuctionSubUiDslResourceNameStorage gAuctionSubBetTimingGaugeBarTexturePath 0x5c .data
// linker-alias: gAuctionSubHelpLayoutNameStorage gAuctionSubBetTimingGaugeBarTexturePath 0x64 .data
char gAuctionSubBetTimingGaugeBarTexturePath[120] =
    "auction/Auc_bet_timingGauge_bar.tex\0"
    "bar_tex\0"
    "com_figure\0\0"
    "auc_foundation_4bit\0"
    "auc_foundation\0\0"
    "auc_sys\0"
    "help";
