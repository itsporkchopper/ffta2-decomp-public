#include "types.h"
typedef struct { u32 a; s32 v; } E;
s32 Dir_CompareShuffleKeys(E *a, E *b) {
    if (a->v < b->v) return -1;
    if (a->v > b->v) return 1;
    return 0;
}
