#include "types.h"

typedef struct G { u8 **resourceTable; } G;
typedef struct R { u8 pad[0x220]; u16 id; u8 kindSelector; } R;
extern G *data_02128b84;
extern void Mem_FreeAny(u8 *v);
extern R *Mem_AllocByCategory(s32 size, s32 z);

R *EfxNodeResource_Allocate(u32 idx, u8 kindSelector, s32 size)
{
    R *resource;
    G *tableState;
    if (idx != 0) {
        if (data_02128b84->resourceTable[idx] != 0) {
            Mem_FreeAny(data_02128b84->resourceTable[idx]);
            data_02128b84->resourceTable[idx] = 0;
        }
        goto alloc;
    }
    idx = 1;
    tableState = data_02128b84;
    goto c;
b:
    if (tableState->resourceTable[idx] != 0) goto inc;
alloc:
    resource = Mem_AllocByCategory(size, 0);
    if (resource == 0) return 0;
    resource->kindSelector = kindSelector;
    resource->id = idx;
    data_02128b84->resourceTable[idx] = (u8 *)resource;
    return resource;
inc:
    idx++;
c:
    if ((s32)idx < 0x80) goto b;
    return 0;
}
