#include "types.h"

typedef struct N {
    u32 tagName, headAllocator, tailAllocator;
    struct N *previousState;
} N;

void FrmHeap_FreeTail(u32 *heapHead)
{
    N *state = (N *)heapHead[11];
    while (state != 0) {
        state->tailAllocator = heapHead[7];
        state = state->previousState;
    }
    heapHead[10] = heapHead[7];
}
