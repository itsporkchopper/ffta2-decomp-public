#include "types.h"
extern void Mem_FreeAny(void *);
void EfxCommandResource_ReleaseEntry(u8 *resourceBytes, s32 entryIndex) {
    if (((void **)(resourceBytes + 0x14))[entryIndex] == 0) return;
    Mem_FreeAny(((void **)(resourceBytes + 0x14))[entryIndex]);
    ((void **)(resourceBytes + 0x14))[entryIndex] = 0;
}
