#include "types.h"

extern void Mem_FreeAny(void *p);
extern void *Mem_AllocByCategory(s32 size, s32 a);

typedef struct { u8 pad[0x42]; u16 id; u8 kind; } O;
typedef struct { O **tab; } G;
extern G *data_02128b74;

O *EfxElementResource_Allocate(s32 idx, s32 kind, s32 size)
{
    O *resource;
    if (idx != 0) {
        if (data_02128b74->tab[idx] != 0) {
            Mem_FreeAny(data_02128b74->tab[idx]);
            data_02128b74->tab[idx] = 0;
        }
    } else {
        idx = 1;
        goto cond;
body:
        if (data_02128b74->tab[idx] != 0) goto next;
    }
    resource = Mem_AllocByCategory(size, 0);
    if (resource == 0) return 0;
    resource->kind = kind;
    resource->id = idx;
    data_02128b74->tab[idx] = resource;
    return resource;
next:
    idx++;
cond:
    if (idx < 0x80) goto body;
    return 0;
}
