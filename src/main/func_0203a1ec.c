#include "types.h"
extern void Mem_FreeAny(void *);
void func_0203a1ec(u8 *o, s32 i) {
    if (((void **)(o + 0x14))[i] == 0) return;
    Mem_FreeAny(((void **)(o + 0x14))[i]);
    ((void **)(o + 0x14))[i] = 0;
}
