#include "types.h"
extern void func_02092554(void);
extern void Battle_QueueUnitAiScriptWorker(void);
void Battle_QueueBackgroundWorkersTask(void)
{
    func_02092554();
    Battle_QueueUnitAiScriptWorker();
}
