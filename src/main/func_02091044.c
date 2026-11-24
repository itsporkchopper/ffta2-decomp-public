#include "types.h"
extern void func_020977d0();
extern void EventScript_ClearQueue();
extern void EventScript_Enqueue(s32);
extern void func_02093b84(s32);
extern void func_02093e0c(s32);
extern void func_02093acc(s32);
void func_02091044(void)
{
    func_020977d0();
    EventScript_ClearQueue();
    EventScript_Enqueue(0);
    func_02093b84(0);
    func_02093e0c(0x27);
    func_02093acc(0);
}
