#include "types.h"

extern void *Mem_AllocTailByCategory(s32 size, s32 z);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void EfxTransform_Init(void *p, s32 a, s32 b);
extern s32 EfxTransform_InitPath(void *p);

typedef struct Node {
    u8 pad0[0xe0];
    u8 *resource;
    struct Node *prev;
    struct Node *next;
    u8 pad1[8];
    u16 key;
    s8 contextIndex;
} Node;
typedef struct { Node *head; Node *tail; } G;
typedef struct { u8 **resources; } T;
extern T *gEfxCurrentTransformResourceTableSlot;
extern G *gEfxCurrentTransformList;

BOOL EfxTransform_Create(s32 resourceIndex, s32 unused, u16 key, s8 contextIndex, u8 s0, u8 s1)
{
    u8 *resource;
    Node *transform = 0;
    resource = gEfxCurrentTransformResourceTableSlot->resources[resourceIndex];
    if (resource == 0) return 0;
    switch (resource[0x9e]) {
    case 0:
        transform = Mem_AllocTailByCategory(0x148, 0);
        MI_CpuFill8(transform, 0, 0x148);
        break;
    case 1:
        transform = Mem_AllocTailByCategory(0x194, 0);
        MI_CpuFill8(transform, 0, 0x194);
        break;
    case 2:
        transform = Mem_AllocTailByCategory(0x198, 0);
        MI_CpuFill8(transform, 0, 0x198);
        break;
    case 3:
        transform = Mem_AllocTailByCategory(0x19c, 0);
        MI_CpuFill8(transform, 0, 0x19c);
        break;
    }
    if (transform == 0) return 0;
    EfxTransform_Init(transform, s0, s1);
    transform->key = key;
    transform->contextIndex = contextIndex;
    transform->resource = resource;
    if (gEfxCurrentTransformList->tail != 0) gEfxCurrentTransformList->tail->next = transform;
    transform->prev = gEfxCurrentTransformList->tail;
    transform->next = 0;
    gEfxCurrentTransformList->tail = transform;
    if (gEfxCurrentTransformList->head == 0) gEfxCurrentTransformList->head = transform;
    if (EfxTransform_InitPath(transform) == 0) return 0;
    return 1;
}
