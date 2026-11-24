#include "types.h"

extern void Mem_Free(void *);

s32 func_ov011_0213471c(u8 *self) {
    if (*(void **)(self + 0x218) != 0) {
        Mem_Free(*(void **)(self + 0x218));
        *(void **)(self + 0x218) = 0;
    }
    return 0;
}
