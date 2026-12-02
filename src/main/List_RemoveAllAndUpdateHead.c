#include "types.h"

typedef struct N ListNode;
extern void List_RemoveAndUpdateHead(ListNode **head, ListNode *node);

void List_RemoveAllAndUpdateHead(ListNode **head)
{
    ListNode *node;
    goto cond;
body:
    List_RemoveAndUpdateHead(head, node);
cond:
    node = *head;
    if (node != 0) goto body;
}
