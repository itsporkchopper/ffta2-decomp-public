#include "types.h"

typedef struct CB {
    u8 pad[0xc];
    void (*f)(s32);
} CB;

typedef struct H {
    u8 pad[0x10];
    s32 f10;
} H;

typedef struct G {
    s32 f0, f4, f8, fc, f10, f14, f18, f1c;
    s32 f20, f24, f28;
    u8 *f2c;
    s32 f30, f34, f38, f3c, f40, f44, f48, f4c;
    u8 f50, f51, f52, f53;
    u8 pad54[0xfc - 0x54];
    s16 sfc;
    u8 pad_fe[2];
    s32 f100;
    u8 pad104[0x108 - 0x104];
    s32 f108;
    u16 s10c;
    u16 s10e;
    s32 f110;
    s32 f114;
    u8 pad118[0x248 - 0x118];
    s32 f248, f24c, f250, f254, f258, f25c, f260;
    u8 pad264[0x484 - 0x264];
    u8 *f484;
    u8 pad488[0x530 - 0x488];
    u8 f530[0x28];
    s32 f558[9];
    u8 pad57c[0x5c0 - 0x57c];
    u8 *f5c0, *f5c4, *f5c8;
} G;

typedef struct Z { u8 pad[0xc]; u16 a; u16 b; } Z;
extern G *data_ov006_02136200;
extern u16 data_ov006_02136100;
extern s8 data_021318a6;
extern s32 data_0212f280;
extern u8 gWorldMapMiniMiniWorldBackTextureName[], gWorldMapMiniMiniWorldGraTextureName[], gWorldMapMiniComFigureTextureName[];
extern u8 gWorldMapMiniAucFoundation4bitTextureName[], gWorldMapMiniAucFoundationTextureName[], gWorldMapMiniComSignalTextureName[];
extern u8 gWorldMapMiniAucSysLayoutName[], gWorldMapMiniMiniMapLayoutName[], gWorldMapMiniHelpLayoutName[];
extern u8 gWorldMapMiniWorldMiniPath[], gWorldMapMiniSsNotRulePalettePath[], gWorldMapMiniSsNotRuleSelPalettePath[];
extern u8 gWorldMapMiniSsRulePalettePath[], gWorldMapMiniSsRuleSelPalettePath[];

extern s32 FileEntry_AreAllDone(void);
extern void func_02020070(s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern u16 *Scene_GetPreviousState(void);
extern void func_020210b4(s32);
extern void Bg_ConfigureSubLayout(s32);
extern void GraphicsHeap_Init(s32);
extern void func_020838e4(s32);
extern void func_02026454(void);
extern s32 Task_Create(s32, void *, s32, s32);
extern void func_02083fd0(void);
extern void func_020840a0(void);
extern void func_ov000_01ffb4f0(void);
extern void Scene3D_SetupProjection(void);
extern void func_020a0820(void);
extern void func_0208f96c(void);
extern void WorldMapMini_BeginSubBgGraphicsLoad(s32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern s32 MenuGraphics_FinishSpriteLoad(void *);
extern s32 MenuGraphics_FinishResourceLoad(void *);
extern void MenuGraphics_QueueSubObjTextures(void *);
extern void MenuGraphics_QueueSubObjPalette(void *);
extern s32 MenuGraphics_PollSpriteTextureTransfer(void *);
extern s32 MenuGraphics_PollPaletteTransfer(void *);
extern void WorldMapMini_WaitForSubBgGraphicsLoad(CB *);
extern void func_020f655c(void);
extern s32 UiTexture_GetOrLoad(s32, void *, s32, s32);
extern s32 UiLayout_Load(void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern H *FileEntry_OpenAndRead(void *, s32);
extern s32 FileEntry_GetSize(H *);
extern s32 SystemData_PollLoads(void);
extern void FileEntry_Close(H *);
extern s32 func_020cb688(s32);
extern s32 func_020a3828(s32, s32, s32);
extern s32 UiTexture_PollTransfers(s32, s32);
extern void Mem_Free(s32);
extern s32 SaveData_GetByteVariable(s32);
extern u8 *func_020e89a0(void);
extern void memcpy(void *, void *, s32);
extern s32 func_020e89b4(s32);
extern s32 UiObj_Create(s32, s32, void *, s32);
extern void WorldMapMini_HandleBaseWindowMessage(void);
extern void WorldMapMini_HandleAreaMapMessage(void);
extern void WorldMapMini_HandleAreaInfoWindowMessage(void);
extern void WorldMapMini_LoadDetailItemIconTiles(CB *);
extern void WorldMapMini_RebuildDetailContent(s32);
extern void WorldMapMini_QueueSubBgGraphicsAndWait(CB *);
extern s32 WorldMapMini_CreateSpriteEntry(s32, s32, s32, s32, s32);
extern void Task_SetPostCallback(CB *, void *);
extern void WorldMapMini_UpdateEffectTransformsAndSprites(void);
extern void func_020e0f28(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void WorldMapMini_UpdateAreaText(s32);
extern u8 *WorldMapMini_AllocateEffectSlot(void);
extern s32 func_020d0f00(s32, void *, void *);
extern void func_020d0f0c(s32, s32);
extern void func_020e8964(CB *, s32);

void WorldMapMini_Initialize(CB *a)
{
    s32 one;
    s32 r5;
    s32 sel;
    H *h0, *h1, *h2, *h3, *h4;
    u8 *p;
    s32 x, y;
    u8 *e;
    u8 *spr;

w0:
    if (FileEntry_AreAllDone() == 0) { a->f(1); goto w0; }
    func_02020070(0x40000);
    data_ov006_02136200 = Mem_AllocFromHeap(6, 0x5d8, 3, 1);
    MI_CpuFill8(data_ov006_02136200, 0, 0x5d8);
    data_ov006_02136200->f248 = -1;
    data_ov006_02136200->sfc = -1;
    {
        u16 *q = Scene_GetPreviousState();
        u16 v0 = q[0];
        u16 v1 = q[1];
        u32 xx;
        q = (u16 *)((u8 *)data_ov006_02136200 + 0x100);
        q[6] = v0;
        q[7] = v1;
        xx = ((u16 *)((u8 *)data_ov006_02136200 + 0x100))[7];
        data_ov006_02136100 = xx;
        if (xx != 2 && xx != 6) data_ov006_02136100 = 6;
    }
    func_020210b4(8);
    if (data_ov006_02136100 == 2) Bg_ConfigureSubLayout(3);
    GraphicsHeap_Init(6);
    func_020838e4(6);
    func_02026454();
    data_ov006_02136200->f0 = Task_Create(6, func_02083fd0, 0, 0xa9);
    data_ov006_02136200->f4 = Task_Create(6, func_020840a0, 0, 0xad);
    data_ov006_02136200->f8 = Task_Create(6, func_ov000_01ffb4f0, 0, 0xb0);
    data_ov006_02136200->fc = Task_Create(6, Scene3D_SetupProjection, 0, 0xab);
    data_ov006_02136200->f10 = Task_Create(6, func_020a0820, 0, 0xa8);
    data_ov006_02136200->f14 = Task_Create(6, func_0208f96c, 0, 0xac);
    switch (data_ov006_02136100) {
    case 2:
        WorldMapMini_BeginSubBgGraphicsLoad(6);
        {
            G *g = data_ov006_02136200;
            MI_CpuFill8(g->f530, 0, 0x28);
            *(s32 *)(g->f530 + 0x1c) = -1;
            *(s32 *)(g->f530 + 0x20) = 5;
            MenuGraphics_BeginResourceLoad(data_ov006_02136200->f530, 0x52, 2);
        }
        {
            u8 *g = (u8 *)data_ov006_02136200 + 0x158;
            MI_CpuFill8(g + 0x400, 0, 0x24);
            *(s32 *)(g + 0x418) = -1;
            *(s32 *)(g + 0x41c) = 5;
            MenuGraphics_BeginResourceLoad((u8 *)data_ov006_02136200 + 0x558, 0x51, 2);
        }
    w1:
        if (MenuGraphics_FinishSpriteLoad(data_ov006_02136200->f530) == 0
            || MenuGraphics_FinishResourceLoad((u8 *)data_ov006_02136200 + 0x558) == 0) {
            a->f(1);
            goto w1;
        }
        MenuGraphics_QueueSubObjTextures(data_ov006_02136200->f530);
        MenuGraphics_QueueSubObjPalette((u8 *)data_ov006_02136200 + 0x558);
    w2:
        if (MenuGraphics_PollSpriteTextureTransfer(data_ov006_02136200->f530) == 0
            || MenuGraphics_PollPaletteTransfer((u8 *)data_ov006_02136200 + 0x558) == 0) {
            a->f(1);
            goto w2;
        }
        WorldMapMini_WaitForSubBgGraphicsLoad(a);
        break;
    case 6:
        break;
    }
    func_020f655c();
    UiTexture_GetOrLoad(0, gWorldMapMiniMiniWorldBackTextureName, 1, 0);
    r5 = UiTexture_GetOrLoad(0, gWorldMapMiniMiniWorldGraTextureName, 1, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniComFigureTextureName, 1, 0);
    data_ov006_02136200->f28 = UiTexture_GetOrLoad(0, gWorldMapMiniAucFoundation4bitTextureName, 3, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniAucFoundationTextureName, 3, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniComSignalTextureName, 2, 0);
    data_ov006_02136200->f18 = UiLayout_Load(gWorldMapMiniAucSysLayoutName, 1);
    data_ov006_02136200->f1c = UiLayout_Load(gWorldMapMiniMiniMapLayoutName, 1);
    data_0212f280 = UiLayout_Load(gWorldMapMiniHelpLayoutName, 2);
w3:
    if (UiResource_AreLoadsComplete() == 0) { a->f(1); goto w3; }
    h0 = FileEntry_OpenAndRead(gWorldMapMiniWorldMiniPath, 6);
    data_ov006_02136200->f108 = h0->f10;
    h1 = FileEntry_OpenAndRead(gWorldMapMiniSsNotRulePalettePath, 6);
    h2 = FileEntry_OpenAndRead(gWorldMapMiniSsNotRuleSelPalettePath, 6);
    h3 = FileEntry_OpenAndRead(gWorldMapMiniSsRulePalettePath, 6);
    h4 = FileEntry_OpenAndRead(gWorldMapMiniSsRuleSelPalettePath, 6);
    data_ov006_02136200->f30 = h1->f10;
    data_ov006_02136200->f34 = FileEntry_GetSize(h1);
    data_ov006_02136200->f38 = h2->f10;
    data_ov006_02136200->f3c = FileEntry_GetSize(h2);
    data_ov006_02136200->f40 = h3->f10;
    data_ov006_02136200->f44 = FileEntry_GetSize(h3);
    data_ov006_02136200->f48 = h4->f10;
    data_ov006_02136200->f4c = FileEntry_GetSize(h4);
w4:
    if (FileEntry_AreAllDone() == 0 || SystemData_PollLoads() == 0) { a->f(1); goto w4; }
    FileEntry_Close(h0);
    FileEntry_Close(h1);
    FileEntry_Close(h2);
    FileEntry_Close(h3);
    FileEntry_Close(h4);
    data_ov006_02136200->f114 = func_020cb688(0);
    data_ov006_02136200->f50 = func_020a3828(r5, data_ov006_02136200->f30, data_ov006_02136200->f34);
    data_ov006_02136200->f51 = func_020a3828(r5, data_ov006_02136200->f38, data_ov006_02136200->f3c);
    data_ov006_02136200->f52 = func_020a3828(r5, data_ov006_02136200->f40, data_ov006_02136200->f44);
    data_ov006_02136200->f53 = func_020a3828(r5, data_ov006_02136200->f48, data_ov006_02136200->f4c);
w5:
    if (UiTexture_PollTransfers(r5, 0) == 0) { a->f(1); goto w5; }
    Mem_Free(data_ov006_02136200->f30);
    Mem_Free(data_ov006_02136200->f38);
    Mem_Free(data_ov006_02136200->f40);
    Mem_Free(data_ov006_02136200->f48);
    sel = SaveData_GetByteVariable(0x16);
    p = func_020e89a0();
    if (data_ov006_02136100 == 2) {
        data_ov006_02136200->f5c0 = Mem_AllocFromHeap(6, 0x1000, 3, 1);
        data_ov006_02136200->f5c4 = Mem_AllocFromHeap(6, 0x400, 3, 1);
        data_ov006_02136200->f5c8 = Mem_AllocFromHeap(6, 0x400, 3, 1);
        memcpy(data_ov006_02136200->f5c0, data_ov006_02136200->f484 + 0x6000, 0x1000);
        memcpy(data_ov006_02136200->f5c4, data_ov006_02136200->f484 + 0x6000, 0x400);
        memcpy(data_ov006_02136200->f5c8, data_ov006_02136200->f484 + 0x7000, 0x400);
        data_ov006_02136200->f100 = func_020e89b4(sel);
        data_021318a6 = ((s8 *)(p + data_ov006_02136200->f100 * 5))[0x74];
    } else {
        if (sel == 0x14) sel = 2;
        data_021318a6 = sel;
    }
    data_ov006_02136200->f24c = 0;
    data_ov006_02136200->f250 = -1;
    data_ov006_02136200->f254 = -1;
    data_ov006_02136200->f258 = -1;
    data_ov006_02136200->f25c = 0;
    data_ov006_02136200->f20 = UiObj_Create(0, 0x7c, WorldMapMini_HandleBaseWindowMessage, 0);
    data_ov006_02136200->f24 = UiObj_Create(0, 0x7c, WorldMapMini_HandleAreaMapMessage, 0);
    data_ov006_02136200->f110 = UiObj_Create(0, 0x7c, WorldMapMini_HandleAreaInfoWindowMessage, 0);
    if (data_ov006_02136100 == 2) {
        WorldMapMini_LoadDetailItemIconTiles(a);
        WorldMapMini_RebuildDetailContent(data_ov006_02136200->f260);
        WorldMapMini_QueueSubBgGraphicsAndWait(a);
        *(s32 *)((u8 *)data_ov006_02136200 + 0x444) = WorldMapMini_CreateSpriteEntry(0, 0xb, 0x40, 0, 0);
    }
    Task_SetPostCallback(a, WorldMapMini_UpdateEffectTransformsAndSprites);
    a->f(2);
    x = data_021318a6;
    e = (u8 *)data_ov006_02136200 + x * 8;
    x = *(s16 *)(e + 0x54) + *(s16 *)(e + 0x58) / 2;
    y = *(s16 *)(e + 0x56) + *(s16 *)(e + 0x5a) / 2;
    func_020e0f28();
    UiTextPanel_SetGroupOffset(2, 0, 0x70);
    UiTextPanel_Show(0, 0x80, 0x23de, 0);
    WorldMapMini_UpdateAreaText(0);
    spr = WorldMapMini_AllocateEffectSlot();
    data_ov006_02136200->f2c = spr;
    *(s32 *)(spr + 0x40) = x;
    *(s32 *)(spr + 0x44) = y;
    *(s32 *)(spr + 0x38) = 0;
    *(s32 *)(spr + 4) = func_020d0f00(4, spr + 8, spr + 0x48);
    func_020d0f0c(*(s32 *)(spr + 4), 1);
w6:
    if (FileEntry_AreAllDone() == 0) { a->f(1); goto w6; }
    func_02020070(0x800);
    func_020e8964(a, 0);
}
