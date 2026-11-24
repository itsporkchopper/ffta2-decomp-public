#include "types.h"
extern void EfxCommandResource_Reset(void *, s32);
void EfxCommandResource_ClearEntries(void *resource) {
    EfxCommandResource_Reset(resource, 0);
}
