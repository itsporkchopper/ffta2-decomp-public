#include "efx_resource_node.h"

void Efx_UnlinkAndDestroyResourceNode(EfxResourceNode *node)
{
    EfxResourceNodeList *nodeList = gEfxCurrentResourceNodeListPointerStorage;
    EfxResourceNode *listNode = nodeList->head;
    goto cond;
body:
    if (listNode == node) {
        if (node->prev != 0) node->prev->next = node->next;
        else nodeList->head = node->next;
        if (node->next != 0) node->next->prev = node->prev;
        else gEfxCurrentResourceNodeListPointerStorage->tail = node->prev;
        Efx_DestroyResourceNode(node);
        return;
    }
    listNode = listNode->next;
cond:
    if (listNode != 0) goto body;
}
