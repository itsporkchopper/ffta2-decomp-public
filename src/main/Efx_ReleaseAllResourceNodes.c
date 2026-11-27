typedef struct N { struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; } G;
extern G *data_02128f1c;
extern void func_020369b0(N *);

void Efx_ReleaseAllResourceNodes(void) {
    goto cond;
body:
    func_020369b0(data_02128f1c->head);
cond:
    if (data_02128f1c->head != 0) goto body;
}
