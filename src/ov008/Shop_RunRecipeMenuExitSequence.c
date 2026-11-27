#include "types.h"

typedef struct { u32 a; u32 b; u32 c; void (*cb)(u32); } CB;

extern s32 gShopMainMessageWindowId;
extern u32 SaveData_GetFlag(u32 a);
extern void SaveData_SetFlag(u32 a, u32 b);
extern void Obj_RequestCloseById(s32 a);
extern u32 Obj_GetStateById(s32 a);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void EventScript_StartQueuedModeScript(u32 a);
extern u32 EventScript_IsQueueActive(void);
extern void Unit_ResolveSelector(u32 a);
extern u32 Unit_GetFaceTextureId(void);
extern void EventScript_EnsureChoiceFaceTexture(u32 a, u32 b);
extern u32 UiResource_AreLoadsComplete(void);

void Shop_RunRecipeMenuExitSequence(CB *p)
{
    if (SaveData_GetFlag(0x30) != 0) {
        return;
    }
    SaveData_SetFlag(0x30, 1);
    Obj_RequestCloseById(gShopMainMessageWindowId);
    for (;;) {
        if (Obj_GetStateById(gShopMainMessageWindowId) == 6) {
            gShopMainMessageWindowId = -1;
            break;
        }
        p->cb(1);
    }
    EventScript_ReleaseChoiceFaceTexture();
    EventScript_StartQueuedModeScript(6);
w1:
    if (EventScript_IsQueueActive() != 0) {
        p->cb(1);
        goto w1;
    }
    Unit_ResolveSelector(0x1a);
    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(), 1);
    for (;;) {
        if (UiResource_AreLoadsComplete() != 0) {
            return;
        }
        p->cb(1);
    }
}
