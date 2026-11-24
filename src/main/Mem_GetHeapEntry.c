#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern E gHeapTable[];

E *Mem_GetHeapEntry(u32 n)
{
    if (n > 0x10) {
        n = 0x10;
    }
    return &gHeapTable[n];
}
