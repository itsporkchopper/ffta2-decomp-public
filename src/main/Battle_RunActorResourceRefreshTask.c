#include "types.h"
extern u8 *Battle_GetContext(void);
extern void UnitActorManager_RefreshActorResources(void *, u32);
extern u32 data_02129a88;
void Battle_RunActorResourceRefreshTask(u32 a)
{
    UnitActorManager_RefreshActorResources(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    data_02129a88 = 0;
}
