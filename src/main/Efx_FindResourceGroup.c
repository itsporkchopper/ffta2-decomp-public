#include "types.h"

typedef struct A { u8 type; u8 pad1; u16 pad2; u16 resourceId; u16 pad3; struct A *next; } A;
extern A *gEfxResourceGroupsByType[4];

A *Efx_FindResourceGroup(A *prototype)
{
    A *group;
    if (prototype == 0) return 0;
    group = gEfxResourceGroupsByType[prototype->type];
    if (group != 0) {
        goto test;
body:
        if (group->resourceId == prototype->resourceId) return group;
        group = group->next;
test:
        if (group != 0) goto body;
    }
    return 0;
}
