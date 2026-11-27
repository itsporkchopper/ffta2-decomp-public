#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; void (*fc)(s32); } S;
extern u32 gShopOverlaySlotId;
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void Overlay_LoadSlot(u32);
extern void ItemMenu_LoadListResources(S *, s32);
extern void ItemMenu_ReleaseListResources(S *, s32);
extern void EventScript_SetOverlayLoadHandshakeState(s32);
extern s32 EventScript_IsQueueActive(void);
extern s32 Shop_RunMainChoiceMenu(S *);
extern void Shop_ExitToQueuedSceneScript(S *);
extern s32 SaveData_GetFlag(s32);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void EventScript_StartQueuedModeScript(s32);
extern void Unit_ResolveSelector(s32);
extern u32 Unit_GetFaceTextureId(void);
extern void EventScript_EnsureChoiceFaceTexture(u32, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern void Overlay_UnloadCurrent(void);

void Shop_RunOverlayTask(S *a)
{
    S *s = a;
    s32 t;
    t = 1;
w1:
    if (EventScript_GetOverlayLoadHandshakeState() != 1) { s->fc(t); goto w1; }
    Overlay_LoadSlot(gShopOverlaySlotId);
    ItemMenu_LoadListResources(s, 0);
    EventScript_SetOverlayLoadHandshakeState(2);
    t = 1;
w2:
    if (EventScript_IsQueueActive() != 0) { s->fc(t); goto w2; }
    if (Shop_RunMainChoiceMenu(s) != 0) Shop_ExitToQueuedSceneScript(s);
    ItemMenu_ReleaseListResources(s, 0);
    if (SaveData_GetFlag(0x4c) == 0) {
        EventScript_ReleaseChoiceFaceTexture();
        EventScript_StartQueuedModeScript(7);
        t = 1;
    w3:
        if (EventScript_IsQueueActive() != 0) { s->fc(t); goto w3; }
        Unit_ResolveSelector(0x1a);
        EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(), 1);
        t = 1;
    w4:
        if (UiResource_AreLoadsComplete() == 0) { s->fc(t); goto w4; }
        ItemMenu_LoadListResources(s, 0);
        if (Shop_RunMainChoiceMenu(s) != 0) Shop_ExitToQueuedSceneScript(s);
        ItemMenu_ReleaseListResources(s, 0);
    }
    Overlay_UnloadCurrent();
    EventScript_StartQueuedModeScript(1);
    t = 1;
    for (;;) s->fc(t);
}
