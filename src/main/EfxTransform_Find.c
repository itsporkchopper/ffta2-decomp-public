#include "types.h"

typedef struct Node {
    u8 pad0[0xe0];
    u8 *resource;
    u8 pad1[4];
    struct Node *next;
    u8 pad2[8];
    u16 key;
} Node;
typedef struct { Node *head; } G;
extern G *gEfxCurrentTransformList;

Node *EfxTransform_Find(u32 key, u32 resourceIndex)
{
    Node *transform = gEfxCurrentTransformList->head;
    goto cond;
body:
    {
        Node *nextTransform = transform->next;
        if (transform->key == key && *(u16 *)(transform->resource + 0x9c) == resourceIndex) return transform;
        transform = nextTransform;
    }
cond:
    if (transform != 0) goto body;
    return 0;
}
