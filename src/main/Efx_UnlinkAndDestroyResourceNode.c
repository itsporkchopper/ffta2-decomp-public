typedef struct N { struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; } G;
extern G *data_02128f1c;
extern void Efx_DestroyResourceNode(N *);

void Efx_UnlinkAndDestroyResourceNode(N *node) {
    G *g = data_02128f1c;
    N *n = g->head;
    goto cond;
body:
    if (n == node) {
        if (node->prev != 0) node->prev->next = node->next;
        else g->head = node->next;
        if (node->next != 0) node->next->prev = node->prev;
        else data_02128f1c->tail = node->prev;
        Efx_DestroyResourceNode(node);
        return;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
