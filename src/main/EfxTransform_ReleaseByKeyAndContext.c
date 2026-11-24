#include "types.h"

extern void Mem_FreeAny(void *p);

typedef struct Node {
    u8 pad0[0xe4];
    struct Node *prev;
    struct Node *next;
    u8 pad1[8];
    u16 key;
    s8 contextIndex;
} Node;
typedef struct { Node *head; Node *tail; } G;
extern G *gEfxCurrentTransformList;

void EfxTransform_ReleaseByKeyAndContext(u32 key, s32 contextIndex)
{
    Node *transform = gEfxCurrentTransformList->head;
    Node *nextTransform;
    goto cond;
body:
    nextTransform = transform->next;
    if (transform->key == key && transform->contextIndex == contextIndex) {
        if (transform->prev != 0) transform->prev->next = nextTransform;
        else gEfxCurrentTransformList->head = nextTransform;
        if (nextTransform != 0) nextTransform->prev = transform->prev;
        else gEfxCurrentTransformList->tail = transform->prev;
        Mem_FreeAny(transform);
    }
    transform = nextTransform;
cond:
    if (transform != 0) goto body;
}
