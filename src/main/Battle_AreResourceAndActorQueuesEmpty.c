#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty();
BOOL Battle_AreResourceAndActorQueuesEmpty(void)
{
    s32 allQueuesEmpty = 0;
    s32 actorQueuesEmpty;
    if (Battle_GetContext()->spriteResourceCache.pendingLoads == 0) {
        if (Battle_GetContext() == 0) {
            actorQueuesEmpty = 1;
        } else {
            actorQueuesEmpty = UnitActor_AreAllQueuesEmpty(&Battle_GetContext()->actorManager);
        }
        if (actorQueuesEmpty != 0) allQueuesEmpty = 1;
    }
    return allQueuesEmpty != 0;
}
