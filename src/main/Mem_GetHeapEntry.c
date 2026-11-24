#include "types.h"

typedef struct {
    u32 baseAddress, heapHandle;
} E;
extern E gHeapTable[];

E *Mem_GetHeapEntry(u32 heapId)
{
    if (heapId > 0x10) {
        heapId = 0x10;
    }
    return &gHeapTable[heapId];
}
