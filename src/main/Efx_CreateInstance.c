#include "types.h"

typedef struct B { u8 type; u8 pad[0x1d3]; struct B *next; struct B *prev; u8 pad2[0x38]; u32 f214; } B;
extern B *gEfxInstancesByType[4];
extern void *gEfxCurrentInstance;
extern void *gEfxCurrentTransformList;
extern void *gEfxCurrentSequenceSlots;
extern void *gEfxCurrentNodeContext;
extern B *Mem_AllocTailByCategory(u32 size, u32 z);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void EfxTransform_InitList(void);
extern void Efx_InitSequenceContexts(void);
extern void EfxNode_InitContext(void);

B *Efx_CreateInstance(B *prototype)
{
    B *instance;
    B *head;
    u8 typeIndex;
    if (prototype == 0) return 0;
    instance = Mem_AllocTailByCategory(0x22c, 0);
    MI_CpuCopy8(prototype, instance, 0x22c);
    typeIndex = prototype->type;
    head = gEfxInstancesByType[typeIndex];
    if (head != 0) {
        head->prev = instance;
    } else {
        head = 0;
    }
    instance->next = head;
    instance->prev = 0;
    gEfxInstancesByType[typeIndex] = instance;
    gEfxCurrentInstance = instance;
    gEfxCurrentTransformList = (u8 *)instance + 0x38;
    EfxTransform_InitList();
    gEfxCurrentSequenceSlots = (u8 *)instance + 0x40;
    Efx_InitSequenceContexts();
    gEfxCurrentNodeContext = (u8 *)instance + 0x88;
    EfxNode_InitContext();
    instance->f214 = 0;
    return instance;
}
