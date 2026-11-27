typedef struct N { struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; } G;
typedef struct { short a; char b; char c; } K;
extern G *gEfxCurrentResourceNodeListPointerStorage;
extern N *Efx_FindResourceNodeByKey(K *);
extern void Efx_DestroyResourceNode(N *);

void Efx_UnlinkAndDestroyResourceByKey(K *k) {
    N *n = Efx_FindResourceNodeByKey(k);
    if (n == 0) return;
    if (n->prev != 0) n->prev->next = n->next;
    else gEfxCurrentResourceNodeListPointerStorage->head = n->next;
    if (n->next != 0) n->next->prev = n->prev;
    else gEfxCurrentResourceNodeListPointerStorage->tail = n->prev;
    Efx_DestroyResourceNode(n);
}
