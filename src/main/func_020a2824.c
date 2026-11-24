#include "types.h"
extern u32 GraphicsHeap_GetUsedSizeById(u32);
u32 func_020a2824(void) {
    return GraphicsHeap_GetUsedSizeById(1) == 0;
}
