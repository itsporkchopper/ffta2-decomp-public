#include "types.h"
extern void EventScript_ClearQueue(void);
extern void EventScript_ProcessSceneAction(s32);
extern void EventScript_Enqueue(s32);
void EventScript_ClearQueueAndProcessSceneAction(void)
{
    EventScript_ClearQueue();
    EventScript_ProcessSceneAction(6);
    EventScript_Enqueue(-1);
}
