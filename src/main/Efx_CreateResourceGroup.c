#include "types.h"

typedef struct A { u8 type; u8 pad1[7]; struct A *next; struct A *prev; u8 pad2[0x22c]; u32 f23c; u32 f240; u32 f244; u32 f248; } A;
extern A *gEfxResourceGroupsByType[4];
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentResourceNodeListPointerStorage;
extern void *gEfxCurrentSequenceResourceTable;
extern void *gEfxCurrentTransformResourceTableSlot;
extern void *gEfxCurrentNodeResourceTableSlot;
extern void *gEfxCurrentElementResourceTableSlot;
extern A *Mem_AllocByCategory(u32 size, u32 z);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void Efx_InitializeResourceNodeList(void);
extern void EfxSequenceResource_InitTable(void);
extern void EfxTransformResource_InitTable(void);
extern void EfxNodeResource_InitTable(void);
extern void EfxElementResource_InitTable(void);

A *Efx_CreateResourceGroup(A *prototype)
{
    A *group;
    A *head;
    u8 typeIndex;
    if (prototype == 0) return 0;
    group = Mem_AllocByCategory(0x24c, 0);
    MI_CpuCopy8(prototype, group, 0x24c);
    typeIndex = prototype->type;
    head = gEfxResourceGroupsByType[typeIndex];
    if (head != 0) {
        head->prev = group;
    } else {
        head = 0;
    }
    group->next = head;
    group->prev = 0;
    gEfxResourceGroupsByType[typeIndex] = group;
    group->f23c = 0;
    group->f240 = 0;
    group->f244 = 0;
    group->f248 = 0;
    gEfxCurrentResourceGroup = group;
    gEfxCurrentResourceNodeListPointerStorage = (u8 *)group + 0x10;
    Efx_InitializeResourceNodeList();
    gEfxCurrentSequenceResourceTable = (u8 *)group + 0x1c;
    EfxSequenceResource_InitTable();
    gEfxCurrentTransformResourceTableSlot = (u8 *)group + 0x220;
    EfxTransformResource_InitTable();
    gEfxCurrentNodeResourceTableSlot = (u8 *)group + 0x224;
    EfxNodeResource_InitTable();
    gEfxCurrentElementResourceTableSlot = (u8 *)group + 0x228;
    EfxElementResource_InitTable();
    return group;
}
