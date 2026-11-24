#include "types.h"

typedef struct G { s32 **resourceTable; } G;
extern G *data_02128b84;
extern void Mem_FreeAny(s32 v);

void EfxNodeResource_ClearTable(void)
{
    s32 i;
    if (data_02128b84->resourceTable == 0) return;
    i = 1;
    goto c;
b:
    if (data_02128b84->resourceTable[i] != 0) {
        Mem_FreeAny((s32)data_02128b84->resourceTable[i]);
        data_02128b84->resourceTable[i] = 0;
    }
    i++;
c:
    if (i < 0x80) goto b;
}
