#include "types.h"

typedef struct A { u8 type; u8 pad1[7]; struct A *next; struct A *prev; } A;
extern A *gEfxResourceGroupsByType[4];
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentResourceNodeListPointerStorage;
extern void *gEfxCurrentSequenceResourceTable;
extern void *gEfxCurrentTransformResourceTableSlot;
extern void *gEfxCurrentNodeResourceTableSlot;
extern void *gEfxCurrentElementResourceTableSlot;
extern void Efx_ReleaseAllResourceNodesThunk(void);
extern void EfxSequenceResource_ClearTable(void);
extern void EfxTransformResource_ReleaseTable(void);
extern void EfxNodeResource_ReleaseTable(void);
extern void EfxElementResource_ReleaseTable(void);
extern void Efx_ReleaseInstancesByResourceGroup(A *n);
extern void Mem_FreeAny(A *n);

void Efx_ReleaseResourceGroup(A *group)
{
    if (group == 0) return;
    if (group->prev != 0) {
        group->prev->next = group->next;
    } else {
        gEfxResourceGroupsByType[group->type] = group->next;
    }
    if (group->next != 0) {
        group->next->prev = group->prev;
    }
    gEfxCurrentResourceGroup = group;
    gEfxCurrentResourceNodeListPointerStorage = (u8 *)group + 0x10;
    Efx_ReleaseAllResourceNodesThunk();
    gEfxCurrentSequenceResourceTable = (u8 *)group + 0x1c;
    EfxSequenceResource_ClearTable();
    gEfxCurrentTransformResourceTableSlot = (u8 *)group + 0x220;
    EfxTransformResource_ReleaseTable();
    gEfxCurrentNodeResourceTableSlot = (u8 *)group + 0x224;
    EfxNodeResource_ReleaseTable();
    gEfxCurrentElementResourceTableSlot = (u8 *)group + 0x228;
    EfxElementResource_ReleaseTable();
    Efx_ReleaseInstancesByResourceGroup(group);
    Mem_FreeAny(group);
}
