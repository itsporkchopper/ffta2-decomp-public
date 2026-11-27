typedef struct N { struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; } G;
extern G *data_02128f1c;
extern void Efx_UnlinkAndDestroyResourceNode(N *);

void Efx_ReleaseAllResourceNodes(void) {
    goto cond;
body:
    Efx_UnlinkAndDestroyResourceNode(data_02128f1c->head);
cond:
    if (data_02128f1c->head != 0) goto body;
}
