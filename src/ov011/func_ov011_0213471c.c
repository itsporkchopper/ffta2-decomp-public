#include "types.h"

extern void func_0201f188(void *);

s32 func_ov011_0213471c(u8 *self) {
    if (*(void **)(self + 0x218) != 0) {
        func_0201f188(*(void **)(self + 0x218));
        *(void **)(self + 0x218) = 0;
    }
    return 0;
}
