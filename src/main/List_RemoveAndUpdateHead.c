#include "types.h"

typedef struct N ListNode;
extern ListNode *List_Remove(ListNode *head, ListNode *node);

void List_RemoveAndUpdateHead(ListNode **head, ListNode *node)
{
    *head = List_Remove(*head, node);
}
