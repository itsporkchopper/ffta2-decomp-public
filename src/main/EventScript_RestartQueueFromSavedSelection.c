#include "types.h"

extern void func_0208ac20(s32);
extern void EventScript_ClearQueue(void);
extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void func_02093e18(void);
extern void func_02089568(void);
extern void EventScript_SetSavedEventFileIndexThunk(s32);
extern void EventScript_LoadResourcesFromSavedSelection(s32);
extern void EventScript_Enqueue(s32);
extern void EventScript_RequestQueueStart(void);
extern u32 *func_020bca7c(void);

void EventScript_RestartQueueFromSavedSelection(void)
{
    u32 *p;
    func_0208ac20(4);
    EventScript_ClearQueue();
    EventScript_ReleaseResourcesAndResetSelection(0);
    func_02093e18();
    func_02089568();
    EventScript_SetSavedEventFileIndexThunk(0x29);
    EventScript_LoadResourcesFromSavedSelection(0);
    EventScript_Enqueue(1);
    EventScript_RequestQueueStart();
    p = func_020bca7c();
    *p |= 0x200;
}
