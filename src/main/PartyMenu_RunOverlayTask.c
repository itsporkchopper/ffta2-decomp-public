#include "types.h"

typedef struct { u8 b0; u8 pad[3]; s32 f4; } E9C;
typedef struct { u8 pad[8]; s32 f8; } T;
extern E9C gPartyMenuEntryModeAndInitialUnitStorage;
extern char abs_0000000b[];
extern void Overlay_LoadById(s32, s32);
extern void Overlay_UnloadById(s32);
extern void Task_Kill(T *);
extern void Scene_SetMenuTaskHandle(s32);
extern void PartyMenu_StepItemMenuOverlay(T *);
extern void PartyMenu_StepUnitMenuOverlay(T *);

void PartyMenu_RunOverlayTask(T *t)
{
    switch (t->f8) {
    case 0:
        t->f8 = 3;
        Overlay_LoadById((s32)abs_0000000b, 1);
        return;
    case 2:
        t->f8 = 1;
        Task_Kill(t);
        Scene_SetMenuTaskHandle(0);
        Overlay_UnloadById((s32)abs_0000000b);
        return;
    default:
        if (gPartyMenuEntryModeAndInitialUnitStorage.b0 == 7) {
            PartyMenu_StepItemMenuOverlay(t);
        } else {
            PartyMenu_StepUnitMenuOverlay(t);
        }
        return;
    }
}
