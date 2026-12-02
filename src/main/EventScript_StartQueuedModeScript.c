#include "types.h"
extern void EventScript_SetDefaultOriginSceneId();
extern void EventScript_Enqueue();
extern void PartyMenu_SetEntryMode();
extern void EventScript_RequestQueueStart();
void EventScript_StartQueuedModeScript(s32 mode)
{
    switch (mode) {
    case 1: EventScript_SetDefaultOriginSceneId(4); EventScript_Enqueue(1); break;
    case 2: EventScript_SetDefaultOriginSceneId(5); EventScript_Enqueue(2); break;
    case 3: EventScript_SetDefaultOriginSceneId(6); EventScript_Enqueue(2); break;
    case 4: EventScript_SetDefaultOriginSceneId(6); EventScript_Enqueue(4); break;
    case 6: EventScript_Enqueue(3); break;
    case 7: EventScript_Enqueue(5); break;
    case 5: PartyMenu_SetEntryMode(5); EventScript_SetDefaultOriginSceneId(3); EventScript_Enqueue(4); break;
    case 8: EventScript_Enqueue(2); break;
    case 9: EventScript_Enqueue(3); break;
    case 10: PartyMenu_SetEntryMode(4); EventScript_SetDefaultOriginSceneId(3); EventScript_Enqueue(7); break;
    default: return;
    }
    EventScript_RequestQueueStart();
}
