#include "types.h"

typedef struct A { u8 type; u8 pad1[7]; struct A *next; struct A *prev; } A;
extern A *gEfxResourceGroupsByType[4];
extern void *gEfxCurrentResourceGroup;
extern void *data_02128f1c;
extern void *data_02128f34;
extern void *data_02128b64;
extern void *data_02128b84;
extern void *data_02128b74;
extern void func_02036774(void);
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
    data_02128f1c = (u8 *)group + 0x10;
    func_02036774();
    data_02128f34 = (u8 *)group + 0x1c;
    EfxSequenceResource_ClearTable();
    data_02128b64 = (u8 *)group + 0x220;
    EfxTransformResource_ReleaseTable();
    data_02128b84 = (u8 *)group + 0x224;
    EfxNodeResource_ReleaseTable();
    data_02128b74 = (u8 *)group + 0x228;
    EfxElementResource_ReleaseTable();
    Efx_ReleaseInstancesByResourceGroup(group);
    Mem_FreeAny(group);
}
