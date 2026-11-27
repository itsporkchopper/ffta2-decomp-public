#include "types.h"

typedef struct { u32 f0; u32 f4; s32 f8; } S;

typedef struct {
    u8 f0;
    u8 pad1;
    u8 pad2[4];
    u16 f6;
    u8 pad3[0x434 - 8];
    u8 f434;
    u8 f435;
    u8 pad4[0x684 - 0x436];
    void *f684;
} G;

typedef struct { u32 f0; u32 f4; G *f8; } H;

extern H gMenuWidgetGridContentFlowObject;
extern u32 gMenuWidgetCompositeListOverlaySlotId;
extern u8 gMenuWidgetCompositeListHelpLayoutKeyStorage[];
extern u8 gMenuWidgetGridContentFlowInitialStatePrefix[];
extern u32 gUiWindowSharedHelpLayoutResource;
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void Overlay_LoadSlot(u32);
extern u32 UiLayout_Load(void *, u32);
extern s32 MsgGroup_GetLoadState(u32);
extern void Msg_LoadGroup(u32, u32, u32);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiTextPanel_AcquireGroup(void);
extern G *Mem_AllocFromHeap(u32, u32, u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern void EventScript_SetOverlayLoadHandshakeState(u32);
extern u16 *Scene_GetPreviousState(void);
extern s32 EventScript_IsQueueActive(void);
extern void MenuWidget_CreateGridContentFlowIfAbsent(void);
extern s32 MenuWidget_GetGridContentFlowStatus(void);
extern u8 *SystemData_GetMenuEntryDefinition(u32);
extern void MenuWidget_RequestGridContentFlowDestroy(void);
extern void Mem_Free(void *);
extern void UiTextPanel_ReleaseGroup(void);
extern void UiResource_FreeLoadedData(u32);
extern void MsgGroup_Unload(u32);
extern void Overlay_UnloadCurrent(void);
extern void Graphics_SetNextScreenFadeSuppressed(u32, u32);
extern void EventScript_StartQueuedModeScript(u32);
extern s32 MenuGraphics_BeginSharedSubDisplaySetup(void);
extern void MenuGraphics_StartSubDisplayMessageTransition(u32);
extern s32 MenuGraphics_PollSharedResourceFadeIn(void);
extern void ClanPub_Create(u32, void *);
extern u8 ClanPub_GetCloseStatus(void);
extern void ClanPub_CopySnapshot(void *);
extern void ClanPub_DestroyIfClosed(void);
extern s32 MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask(void);

static inline void fr(void *p)
{
    if (p != 0) Mem_Free(p);
}

void MenuWidget_RunCompositeListOverlayTask(S *self)
{
    s32 r4;
    u32 r5;
    u32 v;
    switch (self->f8) {
    case 0:
        if (EventScript_GetOverlayLoadHandshakeState() != 1) return;
        Overlay_LoadSlot(gMenuWidgetCompositeListOverlaySlotId);
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gMenuWidgetCompositeListHelpLayoutKeyStorage, 2);
        if (MsgGroup_GetLoadState(0x11) == 0) Msg_LoadGroup(6, 0x11, 1);
        self->f8 = 1;
    case 1:
        if (MsgGroup_GetLoadState(0x11) != 2) return;
        if (UiResource_AreLoadsComplete() == 0) return;
        UiTextPanel_AcquireGroup();
        if (gMenuWidgetGridContentFlowObject.f8 == 0) {
            gMenuWidgetGridContentFlowObject.f8 = Mem_AllocFromHeap(0, 0x688, 5, 1);
            MI_CpuFill8(gMenuWidgetGridContentFlowObject.f8, 0, 0x688);
            MI_CpuCopy8(gMenuWidgetGridContentFlowInitialStatePrefix, gMenuWidgetGridContentFlowObject.f8, 10);
            EventScript_SetOverlayLoadHandshakeState(2);
            self->f8 = 2;
            if (*Scene_GetPreviousState() == 6) gMenuWidgetGridContentFlowObject.f8->f0 = 2;
            return;
        }
        self->f8 = 6;
        return;
    case 2:
        if (EventScript_IsQueueActive() != 0) return;
        self->f8 = 3;
    case 3:
        if (EventScript_IsQueueActive() != 0) return;
        MenuWidget_CreateGridContentFlowIfAbsent();
        self->f8 = 4;
    case 4:
        r5 = 1;
        r4 = MenuWidget_GetGridContentFlowStatus();
        if (r4 == 4) return;
        switch (r4) {
        case 0:
            self->f8 = 10;
            break;
        case 1:
            gMenuWidgetGridContentFlowObject.f8->f435 = SystemData_GetMenuEntryDefinition(gMenuWidgetGridContentFlowObject.f8->f6)[0x2d];
            self->f8 = 5;
            r5 = 8;
            break;
        case 2:
            self->f8 = 10;
            r5 = 4;
            break;
        }
        MenuWidget_RequestGridContentFlowDestroy();
        if (r4 != 1) {
            if (gMenuWidgetGridContentFlowObject.f8 != 0) {
                fr(gMenuWidgetGridContentFlowObject.f8);
                gMenuWidgetGridContentFlowObject.f8 = 0;
            }
            UiTextPanel_ReleaseGroup();
            UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
            gUiWindowSharedHelpLayoutResource = 0;
            MsgGroup_Unload(0x11);
            Overlay_UnloadCurrent();
            Graphics_SetNextScreenFadeSuppressed(2, 1);
        }
        EventScript_StartQueuedModeScript(r5);
        return;
    case 5:
        if (MenuGraphics_BeginSharedSubDisplaySetup() == 0) return;
        MenuGraphics_StartSubDisplayMessageTransition((u16)(gMenuWidgetGridContentFlowObject.f8->f435 + 0x428b));
        self->f8 = 7;
        return;
    case 6:
        if (MenuGraphics_BeginSharedSubDisplaySetup() == 0) return;
        MenuGraphics_StartSubDisplayMessageTransition((u16)(gMenuWidgetGridContentFlowObject.f8->f435 + 0x428b));
        EventScript_SetOverlayLoadHandshakeState(2);
        self->f8 = 7;
    case 7:
        if (MenuGraphics_PollSharedResourceFadeIn() == 0) return;
        if (EventScript_IsQueueActive() != 0) return;
        ClanPub_Create(gMenuWidgetGridContentFlowObject.f8->f6, gMenuWidgetGridContentFlowObject.f8->f684);
        self->f8 = 8;
    case 8:
        gMenuWidgetGridContentFlowObject.f8->f434 = ClanPub_GetCloseStatus();
        if (gMenuWidgetGridContentFlowObject.f8->f434 == 0) return;
        ClanPub_CopySnapshot((u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x46c);
        ClanPub_DestroyIfClosed();
        self->f8 = 9;
    case 9:
        if (MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask() == 0) return;
        if (gMenuWidgetGridContentFlowObject.f8->f434 == 2) {
            gMenuWidgetGridContentFlowObject.f8->f684 = (u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x46c;
            UiTextPanel_ReleaseGroup();
            UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
            gUiWindowSharedHelpLayoutResource = 0;
            MsgGroup_Unload(0x11);
            Overlay_UnloadCurrent();
            v = 10;
            self->f8 = v;
        } else {
            gMenuWidgetGridContentFlowObject.f8->f684 = 0;
            v = 3;
            self->f8 = v;
            v = 9;
        }
        EventScript_StartQueuedModeScript(v);
        return;
    case 10:
        return;
    }
}
