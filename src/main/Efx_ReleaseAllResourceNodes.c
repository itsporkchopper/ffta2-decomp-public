typedef struct N { struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; } G;
extern G *gEfxCurrentResourceNodeListPointerStorage;
extern void Efx_UnlinkAndDestroyResourceNode(N *);

void Efx_ReleaseAllResourceNodes(void) {
    goto cond;
body:
    Efx_UnlinkAndDestroyResourceNode(gEfxCurrentResourceNodeListPointerStorage->head);
cond:
    if (gEfxCurrentResourceNodeListPointerStorage->head != 0) goto body;
}
