#include "types.h"
extern void func_02030454(void *);
void func_0203a1ec(u8 *o, s32 i) {
    if (((void **)(o + 0x14))[i] == 0) return;
    func_02030454(((void **)(o + 0x14))[i]);
    ((void **)(o + 0x14))[i] = 0;
}
