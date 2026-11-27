#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct { u32 x; void *p; u8 a; u8 b; u8 c; u8 d; } S;
typedef struct { u8 pad[0x10]; u8 *v; } H;

extern u8 *gAuctionSub;
extern u8 gAuctionSubBetTimingGaugeBarTexturePath[];
extern u8 gAuctionSubBarTextureNameStorage[];
extern u8 gAuctionSubComFigureTextureNameStorage[];
extern u8 gAuctionSubFoundation4BitTextureNameStorage[];
extern u8 gAuctionSubFoundationTextureNameStorage[];
extern u8 gAuctionSubUiDslResourceNameStorage[];
extern u8 gAuctionSubHelpLayoutNameStorage[];
extern u32 gUiWindowSharedHelpLayoutResource;

extern u16 *Scene_GetPreviousState(void);
extern void MenuGraphics_ResetSubDisplay(void);
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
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
extern H *FileEntry_OpenAndRead(void *, s32);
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
extern u8 *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void AuctionSub_LoadItemPreviewGraphics(void *);
extern void AuctionSub_RebuildDetailDisplay(s32, s32, s32);
extern void AuctionSub_QueueBgResourcesAndWait(void *);
extern void UiTextPanel_AcquireGroup(void);
extern void Mem_Free(void *);

#pragma opt_propagation off
void AuctionSub_Initialize(C *c)
{
    u8 *d;
    u8 *r4;
    H *h;
    s32 r8;
    u8 out[4];
    S s;
    s32 i;
    u8 *p;

    if (*Scene_GetPreviousState() != 6) MenuGraphics_ResetSubDisplay();
    gAuctionSub = Mem_AllocFromHeap(6, 0x994, 3, 1);
    MI_CpuFill8(gAuctionSub, 0, 0x994);
    AuctionSub_BeginBgResourceLoads(6);
    Auction_RequestSharedDataTables();
    d = gAuctionSub;
    MI_CpuFill8(d + 0x160, 0, 0x28);
    *(s32 *)(d + 0x17c) = -1;
    *(s32 *)(d + 0x180) = 5;
    MenuGraphics_BeginResourceLoad(gAuctionSub + 0x160, 0x52, 2);
    d = gAuctionSub;
    MI_CpuFill8(d + 0x188, 0, 0x24);
    *(s32 *)(d + 0x1a0) = -1;
    *(s32 *)(d + 0x1a4) = 5;
    MenuGraphics_BeginResourceLoad(gAuctionSub + 0x188, 0x51, 2);
    for (;;) {
        if (MenuGraphics_FinishSpriteLoad(gAuctionSub + 0x160) && MenuGraphics_FinishResourceLoad(gAuctionSub + 0x188)) break;
        c->cb(1);
    }
    MenuGraphics_QueueSubObjTextures(gAuctionSub + 0x160);
    MenuGraphics_QueueSubObjPalette(gAuctionSub + 0x188);
    for (;;) {
        if (MenuGraphics_PollSpriteTextureTransfer(gAuctionSub + 0x160) && MenuGraphics_PollPaletteTransfer(gAuctionSub + 0x188)) break;
        c->cb(1);
    }
    h = FileEntry_OpenAndRead(gAuctionSubBetTimingGaugeBarTexturePath, 6);
    r4 = h->v;
    r8 = FileEntry_GetSize(h);
    AuctionSub_WaitForBgResourceLoads(c);
    for (;;) {
        if (SystemData_PollLoads() && FileEntry_AreAllDone()) break;
        c->cb(1);
    }
    FileEntry_Close(h);
    *(s32 *)(gAuctionSub + 0x3e0) = AuctionSub_RequestMemoryTextureAndPalette(r4, r8, out, gAuctionSubBarTextureNameStorage);
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        c->cb(1);
    }
    *(s32 *)(gAuctionSub + 0x34) = -1;
    *(s32 *)(gAuctionSub + 0x3e8) = Auction_GetAssignmentGroupIndex(SaveData_GetByteVariable(0x16));
    UiTexture_GetOrLoad(0, gAuctionSubComFigureTextureNameStorage, 3, 0);
    UiTexture_GetOrLoad(0, gAuctionSubFoundation4BitTextureNameStorage, 3, 0);
    p = gAuctionSubFoundationTextureNameStorage;
    UiTexture_GetOrLoad(0, p, 3, 0);
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        c->cb(1);
    }
    UiDsl_InitLoadDescriptor(&s);
    s.p = gAuctionSubUiDslResourceNameStorage;
    s.a = 1;
    s.b = 1;
    s.c = 3;
    s.d = 2;
    *(u32 *)(gAuctionSub + 0x38) = UiDsl_SubmitLoadDescriptor(&s);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gAuctionSubHelpLayoutNameStorage, 2);
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        c->cb(1);
    }
    Auction_GetSavedState();
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        i = 0;
        goto lc;
    lb:
        (gAuctionSub + i)[0x3d4] = 1;
        i++;
    lc:
        if (i < 5) goto lb;
    }
    AuctionSub_LoadItemPreviewGraphics(c);
    AuctionSub_RebuildDetailDisplay(*(s32 *)(gAuctionSub + 0x15c), 1, 0);
    AuctionSub_QueueBgResourcesAndWait(c);
    UiTextPanel_AcquireGroup();
    Mem_Free(r4);
}
