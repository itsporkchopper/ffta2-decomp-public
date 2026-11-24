#include "types.h"
extern void func_020d3b0c(void);
extern void func_02091de4(s32);
extern void EventScript_Enqueue(s32);
void func_02091f30(void)
{
    func_020d3b0c();
    func_02091de4(6);
    EventScript_Enqueue(-1);
}
