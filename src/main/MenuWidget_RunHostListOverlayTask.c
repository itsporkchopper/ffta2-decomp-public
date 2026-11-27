#include "types.h"
typedef struct {
    u8 p0[4]; u16 h4; u8 p6[0x434 - 6]; u8 b434; u8 b435; u8 p436[0x678 - 0x436]; u32 f678;
} Q;
extern struct { u32 p; Q *q; } gMenuWidgetTimedEntryFlowState;
extern u32 gMenuWidgetHostListOverlaySlotId;
extern u8 gMenuWidgetHostListHelpLayoutKeyStorage[];
extern u32 gUiWindowSharedHelpLayoutResource;
extern const u8 gMenuWidgetHostListInitialStateTemplate[];
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void Overlay_LoadSlot(u32);
extern u32 UiLayout_Load(const u8 *, s32);
extern s32 MsgGroup_GetLoadState(s32);
extern void Msg_LoadGroup(s32, s32, s32);
extern s32 EventScript_IsQueueActive(void);
extern void MenuWidget_CreateTimedEntryFlowIfAbsent(void);
extern s32 MenuWidget_GetTimedEntryFlowStatus(void);
extern void MenuWidget_SetTextContentListGate(s32);
extern void MenuWidget_SetMessageImageListBuiltFlag(s32);
extern void Mem_Free(Q *);
extern void UiTextPanel_ReleaseGroup(void);
extern void UiResource_FreeLoadedData(u32);
extern void MsgGroup_Unload(s32);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void Overlay_UnloadCurrent(void);
extern void Graphics_SetNextScreenFadeSuppressed(s32, s32);
extern u8 *SystemData_GetMenuEntryDefinition(u32);
extern void MenuWidget_RequestTimedEntryFlowDestroy(void);
extern void EventScript_StartQueuedModeScript(s32);
extern s32 MenuGraphics_BeginSharedSubDisplaySetup(void);
extern void MenuGraphics_StartSubDisplayMessageTransition(u32);
extern void EventScript_SetOverlayLoadHandshakeState(s32);
extern s32 MenuGraphics_PollSharedResourceFadeIn(void);
extern void ClanPub_Create(u32, u32);
extern u8 ClanPub_GetCloseStatus(void);
extern void ClanPub_CopySnapshot(u8 *);
extern void ClanPub_DestroyIfClosed(void);
extern s32 MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask(void);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiTextPanel_AcquireGroup(void);
extern Q *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void MI_CpuCopy8(const u8 *, void *, s32);

void MenuWidget_RunHostListOverlayTask(u32 *self)
{
    s32 r5;
    s32 r;
    u32 rr;
    switch (self[2]) {
    case 0:
        if (EventScript_GetOverlayLoadHandshakeState() != 1) return;
        Overlay_LoadSlot(gMenuWidgetHostListOverlaySlotId);
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gMenuWidgetHostListHelpLayoutKeyStorage, 2);
        if (MsgGroup_GetLoadState(0x11) == 0) Msg_LoadGroup(6, 0x11, 1);
        self[2] = 1;
    case 1:
        if (MsgGroup_GetLoadState(0x11) != 2) return;
        if (UiResource_AreLoadsComplete() == 0) return;
        UiTextPanel_AcquireGroup();
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        if (gMenuWidgetTimedEntryFlowState.q != 0) {
            self[2] = 6;
            return;
        }
        gMenuWidgetTimedEntryFlowState.q = Mem_AllocFromHeap(0, 0x67c, 5, 1);
        MI_CpuFill8(gMenuWidgetTimedEntryFlowState.q, 0, 0x67c);
        MI_CpuCopy8(gMenuWidgetHostListInitialStateTemplate, gMenuWidgetTimedEntryFlowState.q, 0xc);
        MenuWidget_SetTextContentListGate(0);
        MenuWidget_SetMessageImageListBuiltFlag(0);
        EventScript_SetOverlayLoadHandshakeState(2);
        self[2] = 2;
        return;
    case 2:
        if (EventScript_IsQueueActive() != 0) return;
        self[2] = 3;
    case 3:
        if (EventScript_IsQueueActive() != 0) return;
        MenuWidget_CreateTimedEntryFlowIfAbsent();
        self[2] = 4;
    case 4:
        r5 = 1;
        r = MenuWidget_GetTimedEntryFlowStatus();
        if (r == 3) return;
        switch (r) {
        case 0:

            MenuWidget_SetTextContentListGate(0);
            MenuWidget_SetMessageImageListBuiltFlag(0);
            if (gMenuWidgetTimedEntryFlowState.q != 0) {
                if (gMenuWidgetTimedEntryFlowState.q != 0) Mem_Free(gMenuWidgetTimedEntryFlowState.q);
                gMenuWidgetTimedEntryFlowState.q = 0;
            }
            UiTextPanel_ReleaseGroup();
            UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
            gUiWindowSharedHelpLayoutResource = 0;
            MsgGroup_Unload(0x11);
            UiTextPanel_SetGroupOffset(2, 0, 0);
            Overlay_UnloadCurrent();
            Graphics_SetNextScreenFadeSuppressed(2, 1);
            r5 = 1;
            self[2] = 10;
            break;
        case 1: {
            u8 *t = SystemData_GetMenuEntryDefinition(gMenuWidgetTimedEntryFlowState.q->h4);
            gMenuWidgetTimedEntryFlowState.q->b435 = t[0x2d];
            self[2] = 5;
            r5 = 8;
            break;
        }
        }
        MenuWidget_RequestTimedEntryFlowDestroy();
        EventScript_StartQueuedModeScript(r5);
        return;
    case 5:
        if (MenuGraphics_BeginSharedSubDisplaySetup() == 0) return;
        rr = gMenuWidgetTimedEntryFlowState.q->b435 + 0x8b;
        rr += 0x4200;
        MenuGraphics_StartSubDisplayMessageTransition((u16)rr);
        self[2] = 7;
        return;
    case 6:
        if (MenuGraphics_BeginSharedSubDisplaySetup() == 0) return;
        rr = gMenuWidgetTimedEntryFlowState.q->b435 + 0x8b;
        rr += 0x4200;
        MenuGraphics_StartSubDisplayMessageTransition((u16)rr);
        EventScript_SetOverlayLoadHandshakeState(2);
        self[2] = 7;
    case 7:
        if (MenuGraphics_PollSharedResourceFadeIn() == 0) return;
        if (EventScript_IsQueueActive() != 0) return;
        ClanPub_Create(gMenuWidgetTimedEntryFlowState.q->h4, gMenuWidgetTimedEntryFlowState.q->f678);
        self[2] = 8;
    case 8:
        gMenuWidgetTimedEntryFlowState.q->b434 = ClanPub_GetCloseStatus();
        if (gMenuWidgetTimedEntryFlowState.q->b434 == 0) return;
        ClanPub_CopySnapshot((u8 *)gMenuWidgetTimedEntryFlowState.q + 0x460);
        ClanPub_DestroyIfClosed();
        self[2] = 9;
    case 9:
        if (MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask() == 0) return;
        if (gMenuWidgetTimedEntryFlowState.q->b434 == 2) {
            gMenuWidgetTimedEntryFlowState.q->f678 = (u32)gMenuWidgetTimedEntryFlowState.q + 0x460;
            UiTextPanel_ReleaseGroup();
            UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
            gUiWindowSharedHelpLayoutResource = 0;
            MsgGroup_Unload(0x11);
            UiTextPanel_SetGroupOffset(2, 0, 0);
            Overlay_UnloadCurrent();
            self[2] = 10;
            r5 = 10;
        } else {
            gMenuWidgetTimedEntryFlowState.q->f678 = 0;
            self[2] = 3;
            r5 = 9;
        }
        EventScript_StartQueuedModeScript(r5);
        return;
    case 10:
        break;
    }
}
