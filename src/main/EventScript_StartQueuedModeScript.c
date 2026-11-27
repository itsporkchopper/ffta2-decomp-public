#include "types.h"
extern void func_020917bc();
extern void EventScript_Enqueue();
extern void func_0208ac20();
extern void EventScript_RequestQueueStart();
void EventScript_StartQueuedModeScript(s32 a)
{
    switch (a) {
    case 1: func_020917bc(4); EventScript_Enqueue(1); break;
    case 2: func_020917bc(5); EventScript_Enqueue(2); break;
    case 3: func_020917bc(6); EventScript_Enqueue(2); break;
    case 4: func_020917bc(6); EventScript_Enqueue(4); break;
    case 6: EventScript_Enqueue(3); break;
    case 7: EventScript_Enqueue(5); break;
    case 5: func_0208ac20(5); func_020917bc(3); EventScript_Enqueue(4); break;
    case 8: EventScript_Enqueue(2); break;
    case 9: EventScript_Enqueue(3); break;
    case 10: func_0208ac20(4); func_020917bc(3); EventScript_Enqueue(7); break;
    default: return;
    }
    EventScript_RequestQueueStart();
}
