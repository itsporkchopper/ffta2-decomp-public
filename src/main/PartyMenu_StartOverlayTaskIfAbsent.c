#include "types.h"

typedef struct { u8 b0; u8 pad[3]; s32 f4; } E9C;
typedef struct { u8 pad[8]; s32 f8; } T;
extern E9C gPartyMenuEntryModeAndInitialUnitStorage;
extern s32 Scene_GetMenuTaskHandle(void);
extern T *Task_Create(s32, void *, s32, s32);
extern void Scene_SetMenuTaskHandle(T *);
extern void PartyMenu_SetInitialSelectedUnit(s32);
extern void PartyMenu_RunOverlayTask(void);

void PartyMenu_StartOverlayTaskIfAbsent(s32 a, s32 b)
{
    T *t;
    if (Scene_GetMenuTaskHandle() != 0) return;
    t = Task_Create(0, PartyMenu_RunOverlayTask, 0, 0xb0);
    t->f8 = 0;
    Scene_SetMenuTaskHandle(t);
    if (b != 0) {
        PartyMenu_SetInitialSelectedUnit(a);
        gPartyMenuEntryModeAndInitialUnitStorage.b0 = 3;
    } else {
        PartyMenu_SetInitialSelectedUnit(0);
        gPartyMenuEntryModeAndInitialUnitStorage.b0 = 7;
    }
}
