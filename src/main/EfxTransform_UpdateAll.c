#include "types.h"

extern void EfxTransform_Update(void *n, void *a);

typedef struct Node {
    u8 pad0[0xe8];
    struct Node *next;
    u8 pad1[0xd];
    u8 curvesUpdated : 1;
} Node;
typedef struct { Node *head; } G;
extern G *gEfxCurrentTransformList;

#pragma opt_lifetimes off
void EfxTransform_UpdateAll(void *delta)
{
    Node *transform;
    Node *nextTransform;
    transform = gEfxCurrentTransformList->head;
    goto c1;
b1:
    nextTransform = transform->next;
    transform->curvesUpdated = 0;
    transform = nextTransform;
c1:
    if (transform != 0) goto b1;
    transform = gEfxCurrentTransformList->head;
    goto c2;
b2:
    nextTransform = transform->next;
    if (transform->curvesUpdated == 0) EfxTransform_Update(transform, delta);
    transform = nextTransform;
c2:
    if (transform != 0) goto b2;
}
