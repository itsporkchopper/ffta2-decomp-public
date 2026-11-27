#include "types.h"
extern u32 GraphicsHeap_GetUsedSizeById(u32);
u32 GraphicsHeap_IsSharedTextureHeapEmpty(void) {
    return GraphicsHeap_GetUsedSizeById(1) == 0;
}
