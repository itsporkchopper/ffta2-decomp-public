#include "types.h"

extern struct {
    s8 skipEffects;
    s8 initialEventChoiceIndex;
} gTitleInitialEffectsSkipped;

BOOL Title_ShouldPlayInitialEffects(void)
{
    return gTitleInitialEffectsSkipped.skipEffects == 0;
}

void Title_SkipInitialEffects(void)
{
    gTitleInitialEffectsSkipped.skipEffects = 1;
}

void Title_SetInitialEventChoiceIndex(u8 initialEventChoiceIndex)
{
    gTitleInitialEffectsSkipped.initialEventChoiceIndex = (s8)initialEventChoiceIndex;
}

extern char abs_0000000a[];
extern void SoftReset_SetInhibit(s32);
extern void Overlay_LoadSlot(s32);
extern s32 Title_Main(u8 *);
extern void Overlay_UnloadCurrent(void);
extern void Rand_Init(void);
extern s32 Setup_RunInitialEventSequence(u8 *, s32);
extern s32 System_GetAgbCartridgeCompatibilityFlag(void);
extern void SaveData_SetFlag(s32, s32);
extern void SaveMenu_SetMode(s32);
extern void Scene_SetSubmode(s32);
extern s32 SaveMenu_RunLinkedPayloadLoad(u8 *);
extern void System_SetBackupInitializationResult(s32);
extern void Msg_ReloadBaseGroups(void);
extern void EventScript_ReloadMessageIndex(void);
extern void MenuGraphics_LoadLocalizedIndex(u8 *);
extern s32 EventScript_QueueSceneEntry(s32);
extern void SoftReset_ClearInhibit(s32);
extern void Scene_RequestChange(u32);

void Title_RunScene(u8 *o)
{
    s32 s;
    s32 r;
    SoftReset_SetInhibit(1);
    Overlay_LoadSlot((s32)abs_0000000a);
    s = Title_Main(o);
    Overlay_UnloadCurrent();
    Rand_Init();
    switch (s) {
    case 0:
        r = Setup_RunInitialEventSequence(o, gTitleInitialEffectsSkipped.initialEventChoiceIndex);
        if (System_GetAgbCartridgeCompatibilityFlag() != 0) {
            SaveData_SetFlag(0x37, 1);
            SaveData_SetFlag(0x74a, 1);
        }
        break;
    case 1:
        SaveMenu_SetMode(0);
        Scene_SetSubmode(0);
        r = 8;
        break;
    case 2:
        if (SaveMenu_RunLinkedPayloadLoad(o) != 0) {
            System_SetBackupInitializationResult(1);
            Scene_SetSubmode(0);
            r = 9;
        } else {
            Scene_SetSubmode(0);
            r = 2;
        }
        break;
    case 3:
        SaveMenu_SetMode(3);
        Scene_SetSubmode(0);
        r = 8;
        break;
    case 4:
        Msg_ReloadBaseGroups();
        EventScript_ReloadMessageIndex();
        MenuGraphics_LoadLocalizedIndex(o);
        Scene_SetSubmode(0);
        r = 9;
        break;
    case 6:
        r = EventScript_QueueSceneEntry(0xc);
        break;
    }
    SoftReset_ClearInhibit(1);
    Scene_RequestChange((u16)r);
    for (;;) {
        (*(void (**)(s32))(o + 0xc))(1);
    }
}
