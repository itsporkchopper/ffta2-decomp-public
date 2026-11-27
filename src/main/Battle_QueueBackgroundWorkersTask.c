#include "types.h"
extern void Battle_QueueTileSearchWorker(void);
extern void Battle_QueueUnitAiScriptWorker(void);
void Battle_QueueBackgroundWorkersTask(void)
{
    Battle_QueueTileSearchWorker();
    Battle_QueueUnitAiScriptWorker();
}
