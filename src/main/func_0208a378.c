#include "types.h"

extern void func_0208ac20(s32);
extern void EventScript_ClearQueue(void);
extern void func_02093b84(s32);
extern void func_02093e18(void);
extern void func_02089568(void);
extern void func_02093e0c(s32);
extern void func_02093acc(s32);
extern void EventScript_Enqueue(s32);
extern void EventScript_RequestQueueStart(void);
extern u32 *func_020bca7c(void);

void func_0208a378(void)
{
    u32 *p;
    func_0208ac20(4);
    EventScript_ClearQueue();
    func_02093b84(0);
    func_02093e18();
    func_02089568();
    func_02093e0c(0x29);
    func_02093acc(0);
    EventScript_Enqueue(1);
    EventScript_RequestQueueStart();
    p = func_020bca7c();
    *p |= 0x200;
}
