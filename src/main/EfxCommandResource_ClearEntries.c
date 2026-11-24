#include "types.h"
extern void EfxCommandResource_Reset(void *, s32);
void EfxCommandResource_ClearEntries(void *p) {
    EfxCommandResource_Reset(p, 0);
}
