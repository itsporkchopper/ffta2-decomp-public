#include "types.h"

typedef struct Node {
    u8 pad0[0xe0];
    u8 *resource;
    u8 pad1[4];
    struct Node *next;
} Node;
typedef struct { Node *head; } G;
extern G *gEfxCurrentTransformList;

void EfxTransform_ReplaceResourceReferences(u8 *oldResource, u8 *newResource)
{
    Node *transform = gEfxCurrentTransformList->head;
    Node *nextTransform;
    goto cond;
body:
    nextTransform = transform->next;
    if (transform->resource == oldResource) transform->resource = newResource;
    transform = nextTransform;
cond:
    if (transform != 0) goto body;
}
