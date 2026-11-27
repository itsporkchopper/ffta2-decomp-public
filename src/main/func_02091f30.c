#include "types.h"
extern void EventScript_ClearQueue(void);
extern void EventScript_ProcessSceneAction(s32);
extern void EventScript_Enqueue(s32);
void func_02091f30(void)
{
    EventScript_ClearQueue();
    EventScript_ProcessSceneAction(6);
    EventScript_Enqueue(-1);
}
