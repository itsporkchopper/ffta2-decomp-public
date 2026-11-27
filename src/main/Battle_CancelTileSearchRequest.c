#include "types.h"
typedef struct { u32 f0 : 1; } F;
typedef struct { u8 pad[0x18]; u32 f18; } O;
extern F gBattleTileSearchWorkerQueueHandleStorage;
extern void CallbackQueue_CancelHeadAndRestartWorker(F);
extern void Battle_RemoveTileSearchRequestFromQueue(O *);
void Battle_CancelTileSearchRequest(O *o)
{
    if (o->f18 & 4) {
        if (gBattleTileSearchWorkerQueueHandleStorage.f0 != 0) {
            CallbackQueue_CancelHeadAndRestartWorker(gBattleTileSearchWorkerQueueHandleStorage);
            gBattleTileSearchWorkerQueueHandleStorage.f0 = 0;
        }
    }
    Battle_RemoveTileSearchRequestFromQueue(o);
}
