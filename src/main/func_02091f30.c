#include "types.h"
extern void EventScript_ClearQueue(void);
extern void func_02091de4(s32);
extern void EventScript_Enqueue(s32);
void func_02091f30(void)
{
    EventScript_ClearQueue();
    func_02091de4(6);
    EventScript_Enqueue(-1);
}
