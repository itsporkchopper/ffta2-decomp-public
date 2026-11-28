#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; void (*cb)(s32); } T;
typedef struct { u16 h0; u16 h2; u8 a : 1; u8 b : 1; u8 c : 1; } ZZ;
extern ZZ gMenuGraphicsSubDisplaySetupStateStorage;
extern struct { u8 pad[0x14]; u32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad[0x1b0]; s32 f1b0; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s32 MenuGraphics_PrepareSubDisplayForMenu(s32);
extern void MenuGraphics_ClearUnitPreviewEntries(void);
extern void MenuGraphics_EnableAndLoadSharedSubResources(void);
extern s32 MenuGraphics_FinishAndUploadSharedResourcesThunk(void);
extern void MenuGraphics_StartSubDisplayMessageTransition(s32);
extern s32 Msg_LoadGroup(s32, s32, s32);
extern s32 MsgGroup_GetLoadState(s32);
extern void MenuGraphics_StartUpperSubDisplayTextTransition(u32);
extern void MsgGroup_Unload(s32);
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u32);
extern s32 MenuGraphics_InitializeBattleOrderUnitStrip(void);
extern s32 MenuGraphics_InitializeCollectedUnitStrip(void);
extern void Bg_SetSubScroll(s32, s32, s32);
extern void UnitList_CollectUnits(s32, s32, void *, s32);
extern void MenuGraphics_BeginUnitBg2ImageLoad(u32);
extern u32 Mem_AllocSigned(s32, s32);
extern s32 MenuGraphics_FinishMirroredUnitBg2Images(u32, u32);
extern void Mem_FreeThunk(u32);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern s32 Graphics_IsScreenFadeComplete(s32);
void MenuGraphics_RunSubDisplaySetupTask(T *s)
{
    u32 buf[6];
    s32 i;
    s32 r4, r5;
    u32 p, q;
goto c1;
b1: s->cb(1);
c1: if (MenuGraphics_PrepareSubDisplayForMenu(1) == 0) goto b1;
    gMenuGraphicsSubDisplayTransitionOffsetX.f14 = 0xc;
    if (gMenuGraphicsSubDisplaySetupStateStorage.b == 1) {
        *(u8 *)((u8 *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix + 0x76d) = 1;
        MenuGraphics_ClearUnitPreviewEntries();
    }
    MenuGraphics_EnableAndLoadSharedSubResources();
goto c2;
b2: s->cb(1);
c2: if (MenuGraphics_FinishAndUploadSharedResourcesThunk() == 0) goto b2;
    MenuGraphics_StartSubDisplayMessageTransition(0);
    r4 = Msg_LoadGroup(5, 0xe, 1);
    r5 = Msg_LoadGroup(5, 0xf, 1);
goto c3;
b3: s->cb(1);
c3: if (MsgGroup_GetLoadState(0xe) != 2) goto b3;
goto c4;
b4: s->cb(1);
c4: if (MsgGroup_GetLoadState(0xf) != 2) goto b4;
    { ZZ *g = &gMenuGraphicsSubDisplaySetupStateStorage; if (g->h0 != 0 && g->b == 0) MenuGraphics_StartUpperSubDisplayTextTransition(g->h0); }
    if (r4 != 0) MsgGroup_Unload(0xe);
    { ZZ *g = &gMenuGraphicsSubDisplaySetupStateStorage; u32 hh = g->h2; if (hh != 0 && g->b == 0) MenuGraphics_StartLowerSubDisplayTextTransition(hh); }
    if (r5 != 0) MsgGroup_Unload(0xf);
    if (gMenuGraphicsSubDisplaySetupStateStorage.c == 1) {
goto c5;
b5: s->cb(1);
c5: if (MenuGraphics_InitializeBattleOrderUnitStrip() == 0) goto b5;
    } else {
goto c6;
b6: s->cb(1);
c6: if (MenuGraphics_InitializeCollectedUnitStrip() == 0) goto b6;
    }
    if (gMenuGraphicsSubDisplaySetupStateStorage.b == 1) {
goto c7;
b7: s->cb(1);
c7: if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 != 1) goto b7;
        Bg_SetSubScroll(2, -4, 0);
        UnitList_CollectUnits(2, 0, buf, 6);
        i = 0;
        goto ci;
bi:
        if (buf[i] != 0) MenuGraphics_BeginUnitBg2ImageLoad(buf[i]);
        i++;
ci:
        if (i < 6) goto bi;
        p = Mem_AllocSigned(5, 0xf00);
        q = Mem_AllocSigned(5, 0xc0);
goto c8;
b8: s->cb(1);
c8: if (MenuGraphics_FinishMirroredUnitBg2Images(p, q) == 0) goto b8;
        Mem_FreeThunk(p);
        Mem_FreeThunk(q);
    }
    Graphics_RequestBlackModeFadeIn(2, 0x1e);
    if (Graphics_IsScreenFadeComplete(2) == 0) s->cb(1);
    gMenuGraphicsSubDisplaySetupStateStorage.a = 1;
}
