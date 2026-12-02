#include "battle_action.h"
extern void Battle_ReleaseActionResultNode(BattleActionList *resultListOwner, BattleActionResult *actionResultNode);
extern void *List_Remove(void *head, void *node);
extern void Mem_Free(void *ptr);
void Battle_ReleaseActionList(BattleActionList *resultListOwner)
{
    void *notification;
    BattleActionResult *actionResultNode;
    if (resultListOwner == 0) return;
    actionResultNode = resultListOwner->actionResults;
    goto c1;
b1: Battle_ReleaseActionResultNode(resultListOwner, actionResultNode);
    actionResultNode = resultListOwner->actionResults;
c1: if (actionResultNode != 0) goto b1;
    notification = resultListOwner->notifications;
    goto c2;
b2:
    resultListOwner->notifications = List_Remove(notification, notification);
    Mem_Free(notification);
    notification = resultListOwner->notifications;
c2: if (notification != 0) goto b2;
    if (resultListOwner != 0) Mem_Free(resultListOwner);
}
