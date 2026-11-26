#include "types.h"

typedef struct Self {
    u8 pad[0xc];
    void (*cb)(s32);
} Self;

typedef struct H {
    u8 pad[0x10];
    s32 f10;
} H;

typedef struct R {
    s16 s0;
    s16 s2;
    s8 b4;
    u8 pad5;
    s16 s6;
    s32 w8;
    u8 padc[4];
    u8 d[1];
} R;

typedef struct Pt { s16 x, y; } Pt;
typedef struct D { u8 pad[8]; Pt pts[1]; } D;

typedef struct Loc {
    s16 a, b, c;
    s8 d, e;
} Loc;

typedef struct Obj {
    u8 pad0[2];
    s16 h2;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s32 f10;
    u8 f14[0x44 - 0x14];
    s32 f44;
    s32 f48;
    u8 f4c[0x54 - 0x4c];
    s32 f54;
} Obj;

typedef struct G {
    u8 pad0[0xc0];
    s32 fc0, fc4, fc8, fcc, fd0, fd4;
    D *fd8;
    u8 paddc[0xe4 - 0xdc];
    s32 fe4, fe8, fec, ff0;
    u8 padf4[0xfc - 0xf4];
    u8 bfc, bfd, bfe, bff;
    s16 h100, h102;
    u8 pad104[0x110 - 0x104];
    u32 f110;
    u8 pad114[0x13c - 0x114];
    s32 f13c, f140, f144, f148, f14c, f150, f154, f158, f15c;
    u8 pad160[4];
    s32 f164, f168, f16c, f170, f174, f178, f17c, f180, f184, f188, f18c;
    s32 f190, f194, f198, f19c, f1a0, f1a4, f1a8, f1ac;
    u8 pad1b0[0x1bc - 0x1b0];
    Obj *f1bc;
    Obj *f1c0;
    u8 pad1c4[0x2d8 - 0x1c4];
    s32 f2d8, f2dc;
    u8 pad2e0[0x837c - 0x2e0];
    s16 h837c;
    u8 pad837e[0x8388 - 0x837e];
    s16 h8388;
    u8 pad838a[0x8393 - 0x838a];
    u8 b8393;
    s32 f8394;
    s32 f8398;
    u8 pad839c[0x8470 - 0x839c];
    s32 f8470;
    u8 pad8474[0x8880 - 0x8474];
    s16 h8880, h8882, h8884, h8886;
} G;

extern G *gWorldMap;
extern s32 data_0212f280;
extern s8 gWorldMapAreaPointIndices[];
extern u8 gWorldMapWinSys1TextureName[], gWorldMapWinSys2TextureName[], gWorldMapWinSys3TextureName[], gWorldMapWinMiskTextureName[];
extern u8 gWorldMapWinEventTextureName[], gWorldMapComFigureTextureName[], gWorldMapComSignalTextureName[], gWorldMapWinTitleTextureName[];
extern u8 gWorldMapMapUnderTextureName[], gWorldMapWorldGraTextureName[], gWorldMapWorldWinTextureName[], gWorldMapWeatherWinTextureName[];
extern u8 gWorldMapEriaWeatherTextureName[], gWorldMapWorldGraLayoutName[], gWorldMapHelpLayoutName[];
extern u8 gWorldMapSSelectPalettePath[], gWorldMapS01PalettePath[], gWorldMapSLocaPalettePath[], gWorldMapWolrdBackPalettePath[];
extern u8 gWorldMapWolrdBack2PalettePath[], gWorldMapWorldMiniPath[], gWorldMapWorldPath[], gWorldMapShipLinePath[];
extern u8 gWorldMapAirLine2TexturePath[], gWorldMapAirLine1TexturePath[], gWorldMapAirLineTextureKey[];

extern s32 FileEntry_AreAllDone(void);
extern void func_02020070(s32);
extern void func_020210b4(s32);
extern void GraphicsHeap_Init(s32);
extern void func_020838e4(s32);
extern void func_02026454(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Task_Create(s32, void *, s32, s32);
extern void func_02083fd0(void);
extern void func_020840a0(void);
extern void func_ov000_01ffb4f0(void);
extern void Scene3D_SetupProjection(void);
extern void func_020a0820(void);
extern void func_020a4c54(void);
extern void func_020a4c64(void);
extern void func_0208f96c(void);
extern void EventScript_CreateQueueTask(s32);
extern s32 UiTexture_GetOrLoad(s32, void *, s32, s32);
extern s32 UiLayout_Load(void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 SaveData_GetByteVariable(s32);
extern H *FileEntry_OpenAndRead(void *, s32);
extern s32 func_020918b4(void);
extern s32 FileEntry_GetSize(H *);
extern void FileEntry_Close(H *);
extern u8 func_020a3828(s32, s32, s32);
extern s32 UiTexture_PollTransfers(s32, s32);
extern s32 func_020a4120(void *, void *, void *, s32);
extern void Mem_Free(void *);
extern s32 UiObj_Create(s32, s32, void *, s32);
extern void UiObj_ShowTree(s32);
extern void SystemData_LoadTable(s32, s32);
extern void func_020f655c(void);
extern s32 SystemData_PollLoads(void);
extern void func_020e0f28(void);
extern void func_020f535c(void);
extern s32 func_020cb1d4(s32);
extern s32 func_020cb20c(s32);
extern void WorldMap_SetNodeInfoPanelVisible(s32);
extern void WorldMap_SetAreaInfoPanelVisible(s32);
extern Obj *WorldMap_AllocateEffectSlot(void);
extern s32 func_020d0f00(s32, void *, void *);
extern void func_020d0f0c(s32, s32);
extern void WorldMap_SetMenuButtonVisible(s32);
extern u32 func_02100c70(void);
extern s32 EventAudio_LoadMidi(s32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
extern void WorldMap_ResetMarkerToCurrentArea(void);
extern void WorldMap_ResetCursorToArea(s32, s32);
extern void Task_SetPostCallback(void *, void *);
extern void SndPlayer_Start(s32, s32);
extern void WorldMap_HandleAirLineMessage(void);
extern void WorldMap_HandleMapViewMessage(void);
extern void WorldMap_HandleAreaTextureMessage(void);
extern void WorldMap_HandleAreaViewOverlayMessage(void);
extern void func_ov003_02135b84(void);
extern void func_ov003_02135c48(void);
extern void func_ov003_02135d80(void);
extern void func_ov003_02135eb8(void);
extern void func_ov003_02135ff0(void);
extern void WorldMap_HandleNodeInfoPanelMessage(void);
extern void WorldMap_HandleAreaInfoPanelMessage(void);
extern void WorldMap_HandleMenuButtonMessage(void);
extern void WorldMap_UpdateEffectTransformsAndTextPosition(void);

#define WAIT(c) for (;;) { if (c) break; self->cb(1); }

#pragma opt_propagation off
void WorldMap_Init(Self *self)
{
    u8 *p;
    H *h0, *h1, *h2, *h4, *h3, *h5, *h6, *h7, *h8;
    s32 z0, z1, z2, z3;
    R *r;
    Obj *o;
    Loc l;

    WAIT(FileEntry_AreAllDone());
    func_02020070(0x40000);
    func_020210b4(3);
    GraphicsHeap_Init(4);
    func_020838e4(4);
    func_02026454();
    gWorldMap = Mem_AllocFromHeap(6, 0x8dc4, 3, 1);
    MI_CpuFill8(gWorldMap, 0, 0x8dc4);
    gWorldMap->h837c = -1;
    gWorldMap->h8388 = -1;
    gWorldMap->f8394 = -1;
    gWorldMap->b8393 = 0;
    gWorldMap->f8398 = -1;
    gWorldMap->f190 = Task_Create(6, func_02083fd0, 0, 0xa8);
    gWorldMap->f194 = Task_Create(6, func_020840a0, 0, 0xac);
    gWorldMap->f198 = Task_Create(6, func_ov000_01ffb4f0, 0, 0xae);
    gWorldMap->f19c = Task_Create(6, Scene3D_SetupProjection, 0, 0xaa);
    gWorldMap->f1a0 = Task_Create(6, func_020a0820, 0, 0xa7);
    gWorldMap->f1a4 = Task_Create(6, func_020a4c54, 0, 0xa6);
    gWorldMap->f1a8 = Task_Create(6, func_020a4c64, 0, 0xa9);
    gWorldMap->f1ac = Task_Create(6, func_0208f96c, 0, 0xab);
    EventScript_CreateQueueTask(0x82);
    p = gWorldMapWinSys1TextureName;
    UiTexture_GetOrLoad(0, p, 2, 0);
    p = gWorldMapWinSys2TextureName;
    UiTexture_GetOrLoad(0, p, 2, 0);
    p = gWorldMapWinSys3TextureName;
    UiTexture_GetOrLoad(0, p, 2, 0);
    p = gWorldMapWinMiskTextureName;
    UiTexture_GetOrLoad(0, p, 2, 0);
    p = gWorldMapWinEventTextureName;
    UiTexture_GetOrLoad(0, p, 2, 0);
    p = gWorldMapComFigureTextureName;
    UiTexture_GetOrLoad(0, p, 2, 0);
    p = gWorldMapComSignalTextureName;
    UiTexture_GetOrLoad(0, p, 2, 0);
    p = gWorldMapWinTitleTextureName;
    UiTexture_GetOrLoad(0, p, 3, 0);
    gWorldMap->f184 = UiTexture_GetOrLoad(0, gWorldMapMapUnderTextureName, 1, 0);
    gWorldMap->f178 = UiTexture_GetOrLoad(0, gWorldMapWorldGraTextureName, 1, 0);
    gWorldMap->f17c = UiTexture_GetOrLoad(0, gWorldMapWorldWinTextureName, 2, 0);
    gWorldMap->f180 = UiTexture_GetOrLoad(0, gWorldMapWeatherWinTextureName, 2, 0);
    gWorldMap->f188 = UiTexture_GetOrLoad(0, gWorldMapEriaWeatherTextureName, 2, 0);
    gWorldMap->f18c = UiLayout_Load(gWorldMapWorldGraLayoutName, 1);
    data_0212f280 = UiLayout_Load(gWorldMapHelpLayoutName, 2);
    WAIT(UiResource_AreLoadsComplete());
    gWorldMap->h100 = SaveData_GetByteVariable(0x16);
    gWorldMap->h102 = gWorldMap->h100;
    gWorldMap->f110 = 0x3f800000;
    gWorldMap->fec = 0;
    gWorldMap->ff0 = 0;
    h0 = FileEntry_OpenAndRead(gWorldMapSSelectPalettePath, 6);
    h1 = FileEntry_OpenAndRead(gWorldMapS01PalettePath, 6);
    h2 = FileEntry_OpenAndRead(gWorldMapSLocaPalettePath, 6);
    h3 = FileEntry_OpenAndRead(gWorldMapWolrdBackPalettePath, 6);
    h4 = FileEntry_OpenAndRead(gWorldMapWolrdBack2PalettePath, 6);
    h5 = FileEntry_OpenAndRead(gWorldMapWorldMiniPath, 6);
    h6 = FileEntry_OpenAndRead(gWorldMapWorldPath, 6);
    if (func_020918b4() != 0) {
        h7 = FileEntry_OpenAndRead(gWorldMapShipLinePath, 6);
        if (gWorldMap->h100 == 9) {
            h8 = FileEntry_OpenAndRead(gWorldMapAirLine2TexturePath, 6);
        } else {
            h8 = FileEntry_OpenAndRead(gWorldMapAirLine1TexturePath, 6);
        }
    } else {
        h7 = 0;
        h8 = h7;
    }
    z0 = FileEntry_GetSize(h0);
    z1 = FileEntry_GetSize(h1);
    z2 = FileEntry_GetSize(h2);
    z3 = FileEntry_GetSize(h3);
    FileEntry_GetSize(h4);
    gWorldMap->fc0 = h0->f10;
    gWorldMap->fc4 = h1->f10;
    gWorldMap->fc8 = h2->f10;
    gWorldMap->fcc = h3->f10;
    gWorldMap->fd0 = h4->f10;
    gWorldMap->fd4 = h5->f10;
    gWorldMap->fd8 = (D *)h6->f10;
    if (h7 == 0) {
        r = 0;
        gWorldMap->fe4 = (s32)r;
    } else {
        gWorldMap->fe4 = h7->f10;
        r = (R *)h8->f10;
    }
    WAIT(FileEntry_AreAllDone());
    FileEntry_Close(h0);
    FileEntry_Close(h1);
    FileEntry_Close(h2);
    FileEntry_Close(h3);
    FileEntry_Close(h4);
    FileEntry_Close(h5);
    FileEntry_Close(h6);
    if (h7 != 0) {
        FileEntry_Close(h7);
        FileEntry_Close(h8);
    }
    gWorldMap->bfc = func_020a3828(gWorldMap->f178, gWorldMap->fc0, z0);
    gWorldMap->bfd = func_020a3828(gWorldMap->f178, gWorldMap->fc4, z1);
    gWorldMap->bfe = func_020a3828(gWorldMap->f178, gWorldMap->fc8, z2);
    gWorldMap->bff = func_020a3828(gWorldMap->f184, gWorldMap->fcc, z3);
    for (;;) {
        if (UiTexture_PollTransfers(gWorldMap->f178, 0) != 0 && UiTexture_PollTransfers(gWorldMap->f184, 0) != 0) break;
        self->cb(1);
    }
    if (h7 != 0) {
        u8 *q;
        s32 off;
        l.a = 0;
        l.b = r->s0;
        l.c = r->s2;
        l.d = r->b4;
        l.e = 1;
        q = r->d;
        q += r->w8;
        gWorldMap->fe8 = func_020a4120(&l, r->d, gWorldMapAirLineTextureKey, 1);
        func_020a3828(gWorldMap->fe8, (s32)q, r->s6);
        WAIT(UiResource_AreLoadsComplete());
        {
            s32 i;
            Pt *pts;
            s32 x;
            pts = gWorldMap->fd8->pts;
            i = gWorldMapAreaPointIndices[9];
            x = pts[i].x;
            pts = &pts[i];
            gWorldMap->h8880 = x - 4;
            gWorldMap->h8882 = pts->y - r->s2 + 4;
        }
        gWorldMap->h8884 = 0xc8;
        gWorldMap->h8886 = r->s2;
        Mem_Free(r);
        gWorldMap->f170 = UiObj_Create(0, 0x7c, WorldMap_HandleAirLineMessage, 0);
        UiObj_ShowTree(gWorldMap->f170);
    }
    SystemData_LoadTable(8, -1);
    SystemData_LoadTable(9, -1);
    SystemData_LoadTable(0xb, -1);
    SystemData_LoadTable(0xa, -1);
    func_020f655c();
    WAIT(SystemData_PollLoads());
    func_020e0f28();
    func_020f535c();
    gWorldMap->f13c = func_020cb1d4(0);
    gWorldMap->f140 = func_020cb20c(0);
    gWorldMap->f144 = UiObj_Create(0, 0x7c, WorldMap_HandleMapViewMessage, 0);
    gWorldMap->f148 = UiObj_Create(0, 0x7c, WorldMap_HandleAreaTextureMessage, 0);
    gWorldMap->f16c = UiObj_Create(0, 0x7c, WorldMap_HandleAreaViewOverlayMessage, 0);
    gWorldMap->f14c = UiObj_Create(0, 0x7c, func_ov003_02135b84, 0);
    gWorldMap->f150 = UiObj_Create(0, 0x7c, func_ov003_02135c48, 0);
    gWorldMap->f154 = UiObj_Create(0, 0x7c, func_ov003_02135d80, 0);
    gWorldMap->f158 = UiObj_Create(0, 0x7c, func_ov003_02135eb8, 0);
    gWorldMap->f15c = UiObj_Create(0, 0x7c, func_ov003_02135ff0, 0);
    gWorldMap->f164 = UiObj_Create(0, 0x7c, WorldMap_HandleNodeInfoPanelMessage, 0);
    gWorldMap->f168 = UiObj_Create(0, 0x7c, WorldMap_HandleAreaInfoPanelMessage, 0);
    gWorldMap->f174 = UiObj_Create(0, 0x1c0, WorldMap_HandleMenuButtonMessage, 0);
    UiObj_ShowTree(gWorldMap->f144);
    UiObj_ShowTree(gWorldMap->f148);
    UiObj_ShowTree(gWorldMap->f14c);
    UiObj_ShowTree(gWorldMap->f150);
    UiObj_ShowTree(gWorldMap->f154);
    UiObj_ShowTree(gWorldMap->f158);
    UiObj_ShowTree(gWorldMap->f15c);
    UiObj_ShowTree(gWorldMap->f164);
    UiObj_ShowTree(gWorldMap->f168);
    UiObj_ShowTree(gWorldMap->f16c);
    UiObj_ShowTree(gWorldMap->f174);
    WorldMap_SetNodeInfoPanelVisible(0);
    WorldMap_SetAreaInfoPanelVisible(0);
    o = WorldMap_AllocateEffectSlot();
    gWorldMap->f1bc = o;
    o->f44 = 0x1000;
    o->h2 = 0;
    o->f4 = 0;
    o->f8 = 0;
    o->f48 = 0x15bf0;
    o->f10 = func_020d0f00(4, o->f14, o->f4c);
    func_020d0f0c(o->f10, 1);
    o = WorldMap_AllocateEffectSlot();
    gWorldMap->f1c0 = o;
    o->f44 = 0x1000;
    o->h2 = 0;
    o->f4 = 0;
    o->f8 = 0;
    if (h7 != 0) {
        o->f48 = 0x15bf0;
        o->f10 = func_020d0f00(0x10, o->f14, o->f4c);
        func_020d0f0c(o->f10, 1);
        if (gWorldMap->h100 == 9) o->f54 = -1; else o->f54 = 1;
        WorldMap_SetMenuButtonVisible(0);
    } else {
        o->f48 = 0x3adf8;
        o->f10 = func_020d0f00(1, o->f14, o->f4c);
        func_020d0f0c(o->f10, 1);
        gWorldMap->f2d8 = 1;
        gWorldMap->f2dc = gWorldMap->f2d8;
        func_020d0f0c(o->f10, gWorldMap->f2d8);
    }
    if ((func_02100c70() & 1) == 0) {
        gWorldMap->f8470 = EventAudio_LoadMidi(0x26);
        WAIT(SndPlayer_FinishArchiveLoad(gWorldMap->f8470));
    }
    WorldMap_ResetMarkerToCurrentArea();
    {
        s32 a = SaveData_GetByteVariable(0x16);
        WorldMap_ResetCursorToArea(a, SaveData_GetByteVariable(0x16));
    }
    Task_SetPostCallback(self, WorldMap_UpdateEffectTransformsAndTextPosition);
    self->cb(2);
    if (gWorldMap->f8470 != 0) {
        SndPlayer_Start(gWorldMap->f8470, 0);
    }
    WAIT(FileEntry_AreAllDone());
    func_02020070(0x800);
}
