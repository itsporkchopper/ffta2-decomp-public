#include "types.h"

typedef struct {
    s16 h0;
    u8 pad2[2];
    u8 b4;
    u8 pad5[0x1c - 5];
    s32 w1c;
    void *p20;
} G;

extern G gMenuUnitListRuntimeHeader;
extern u8 gBtStatusDslResourceName[];
extern u8 gHelpDslResourceName[];
extern void *gUiWindowSharedStatusLayoutResource;
extern void *gUiWindowSharedHelpLayoutResource;

extern void Scene_StartRuntimeTasks(s32);
extern s32 Map_IsInitialized(void);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetWrapEnabled(s32);
extern s32 PartyMenu_GetEntryMode(void);
extern void Map_SetDirectQuadSubmissionEnabled(s32);
extern void Map_RequestDefaultLoad(s32);
extern s32 Map_IsLoaded(void);
extern void Map_SetCellHighBitInverted(s32, s32, s32);
extern void Map_SetQuadGroupVisible(s32, s32);
extern void MapCursor_InitForCurrentMap(void);
extern s32 ResourceHeap_Alloc(s32, s32);
extern void Sound_RequestCommonBanks(s32);
extern void ItemIcon_StartPaletteLoad(s32);
extern void ItemIcon_StartBankRead(s32, s32);
extern void Scene_EnsureSharedWindowTextures(void);
extern void *UiLayout_Load(void *, s32);
extern void MenuSprites_StartContextCreationTask(s32);
extern s32 Scene_FinishSharedWindowTextureRebinding(void);
extern s32 ItemIcon_PollLoads(void);
extern s32 Sound_FinishCommonBankLoads(s32);
extern s32 ItemInfo_IsTaskActive(void);
extern void UiWindow_CreateSharedWindows(s32);
extern void ResourceLoad_BeginEntryDataPairLoads(s32, s32);
extern s32 ResourceLoad_PollEntryDataPairLoads(void);
extern void MenuUnitList_InitializeTemplateUnit(void);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern s32 MenuSprites_HasContext(void);
extern void MenuUnitList_BuildEntries(s32);
extern s32 MenuUnitList_ProcessSpriteCreationBatch(void);
extern s32 MenuSprites_IsResourceLoadQueueEmpty(void);
extern s32 PartyMenu_IsSceneMusicEnabled(void);
extern void *EventAudio_LoadMidi(s32);
extern s32 SndPlayer_FinishArchiveLoad(void *);
extern void SndPlayer_Start(void *, s32);
extern void PartyMenu_StartTaskIfAbsent(void);
extern s32 PartyMenu_IsMenuTaskAbsent(void);
extern void MenuUnitList_ReleaseEntryStorage(void);
extern void ItemIcon_UnloadSlot(s32);
extern void ResourceHeap_Free(s32, s32);
extern void Map_RequestUnload(void);
extern s32 Map_IsUnloadedOrUninitialized(void);
extern void SndPlayer_FadeVolume(void *, s32, s32);
extern void SndPlayer_UnloadArchive(void *);
extern s32 FileEntry_AreAllDone(void);
extern void MenuSprites_StartContextDestructionTask(void);
extern void Scene_PauseBattleRuntimeTasks(void);
extern void MapCursor_DisableGlobal(void);
extern void Map_ReleaseContext(void);
extern void Sound_UnloadCommonBanks(s32);
extern void MenuUnitList_ReleaseSharedUiResources(void);
extern s32 Map_IsContextMissing(void);
extern s32 MenuSprites_IsContextMissing(void);

s32 PartyMenu_StepSceneLifecycle(void) {
    G *g = &gMenuUnitListRuntimeHeader;
    s32 a, b, c;
    switch (gMenuUnitListRuntimeHeader.h0) {
    case 1:
        Scene_StartRuntimeTasks(0);
        gMenuUnitListRuntimeHeader.h0 = 4;
        break;
    case 4:
        if (Map_IsInitialized() == 0) break;
        {
            s32 v = 0x1772;
            MapCursor_SetMode(0);
            MapCursor_SetSuspended(1);
            MapCursor_SetWrapEnabled(1);
            if (PartyMenu_GetEntryMode() == 1) v = 0x1772;
            Map_SetDirectQuadSubmissionEnabled(1);
            Map_RequestDefaultLoad(v);
        }
        gMenuUnitListRuntimeHeader.h0 = 5;
        break;
    case 5:
        if (Map_IsLoaded() == 0) break;
        if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4 || PartyMenu_GetEntryMode() == 5) {
            Map_SetCellHighBitInverted(0, 0, 0);
            Map_SetQuadGroupVisible(5, 0);
            Map_SetQuadGroupVisible(1, 0);
        }
        MapCursor_InitForCurrentMap();
        gMenuUnitListRuntimeHeader.h0 = 9;
        break;
    case 9:
        g->w1c = ResourceHeap_Alloc(0, 0x18000);
        Sound_RequestCommonBanks(8);
        ItemIcon_StartPaletteLoad(7);
        ItemIcon_StartBankRead(0, g->w1c);
        ItemIcon_StartBankRead(1, g->w1c + 0x8000);
        if (PartyMenu_GetEntryMode() != 5) {
            ItemIcon_StartBankRead(2, g->w1c + 0x10000);
        }
        Scene_EnsureSharedWindowTextures();
        gUiWindowSharedStatusLayoutResource = UiLayout_Load(gBtStatusDslResourceName, 2);
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gHelpDslResourceName, 2);
        MenuSprites_StartContextCreationTask(6);
        gMenuUnitListRuntimeHeader.h0 = 10;
        break;
    case 10:
        a = 0xd;
        b = Scene_FinishSharedWindowTextureRebinding();
        c = ItemIcon_PollLoads();
        if (Sound_FinishCommonBankLoads(8) == 0 || b == 0) break;
        if (ItemInfo_IsTaskActive() == 0 || c == 0) break;
        UiWindow_CreateSharedWindows(0);
        if (PartyMenu_GetEntryMode() == 1) a = 0xb;
        gMenuUnitListRuntimeHeader.h0 = a;
        break;
    case 11:
        ResourceLoad_BeginEntryDataPairLoads(0, 7);
        gMenuUnitListRuntimeHeader.h0 = 0xc;
        break;
    case 12:
        if (ResourceLoad_PollEntryDataPairLoads() == 0) break;
        MenuUnitList_InitializeTemplateUnit();
        ResourceLoad_ReleaseEntryDataPair();
        gMenuUnitListRuntimeHeader.h0 = 0xd;
        break;
    case 13:
        if (MenuSprites_HasContext() == 0) break;
        MenuUnitList_BuildEntries(9);
        MenuUnitList_ProcessSpriteCreationBatch();
        gMenuUnitListRuntimeHeader.h0 = 0xe;
        break;
    case 14:
        if (MenuSprites_IsResourceLoadQueueEmpty() == 0) break;
        if (MenuUnitList_ProcessSpriteCreationBatch() != 0) {
            gMenuUnitListRuntimeHeader.h0 = 0xe;
        } else if (PartyMenu_IsSceneMusicEnabled() == 0) {
            gMenuUnitListRuntimeHeader.h0 = 0x11;
        } else {
            void *t = EventAudio_LoadMidi(0x27);
            g->p20 = t;
            gMenuUnitListRuntimeHeader.h0 = 2;
            if (t == 0) gMenuUnitListRuntimeHeader.h0 = 0x11;
        }
        break;
    case 2:
        if (SndPlayer_FinishArchiveLoad(g->p20) == 0) break;
        SndPlayer_Start(g->p20, 0);
        gMenuUnitListRuntimeHeader.h0 = 0x11;
        break;
    case 17:
        PartyMenu_StartTaskIfAbsent();
        gMenuUnitListRuntimeHeader.h0 = 0x12;
        break;
    case 18:
        if (PartyMenu_IsMenuTaskAbsent() == 0) break;
        gMenuUnitListRuntimeHeader.h0 = 0xf;
        break;
    case 15:
        MenuUnitList_ReleaseEntryStorage();
        ItemIcon_UnloadSlot(3);
        ItemIcon_UnloadSlot(0);
        ItemIcon_UnloadSlot(1);
        ItemIcon_UnloadSlot(2);
        if (g->w1c != 0) {
            ResourceHeap_Free(0, g->w1c);
            g->w1c = 0;
        }
        MapCursor_SetMode(0);
        MapCursor_SetSuspended(1);
        MapCursor_SetWrapEnabled(0);
        gMenuUnitListRuntimeHeader.h0 = 6;
        break;
    case 6:
        Map_RequestUnload();
        gMenuUnitListRuntimeHeader.h0 = 7;
        break;
    case 7:
        if (Map_IsUnloadedOrUninitialized() == 0) break;
        if (g->p20 != 0) {
            SndPlayer_FadeVolume(g->p20, 0x10, 0);
            gMenuUnitListRuntimeHeader.h0 = 3;
        } else {
            gMenuUnitListRuntimeHeader.h0 = 8;
        }
        break;
    case 3:
        if (g->p20 != 0 && *(s32 *)((u8 *)g->p20 + 0xb0) == 0) {
            SndPlayer_UnloadArchive(g->p20);
            g->p20 = 0;
        }
        if (g->p20 == 0) gMenuUnitListRuntimeHeader.h0 = 8;
        break;
    case 8:
        if (FileEntry_AreAllDone() == 0) break;
        MenuSprites_StartContextDestructionTask();
        Scene_PauseBattleRuntimeTasks();
        MapCursor_DisableGlobal();
        Map_ReleaseContext();
        Sound_UnloadCommonBanks(8);
        gMenuUnitListRuntimeHeader.h0 = 0x10;
        break;
    case 16:
        if (Sound_FinishCommonBankLoads(g->b4) == 0) break;
        MenuUnitList_ReleaseSharedUiResources();
        gMenuUnitListRuntimeHeader.h0 = 0x13;
        break;
    case 19:
        if (Map_IsContextMissing() == 0) break;
        if (MenuSprites_IsContextMissing() == 0) break;
        gMenuUnitListRuntimeHeader.h0 = 0x14;
        return 4;
    case 20:
        break;
    }
    return 6;
}
