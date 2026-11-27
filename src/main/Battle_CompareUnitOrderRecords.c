#include "types.h"

typedef struct O {
    u32 id;
    s16 h4;
    u8 b6, b7, b8, b9, ba;
} O;

s32 Battle_CompareUnitOrderRecords(O *a, O *b)
{
    if (a == b) return 0;
    if (a->ba != 0) return -1;
    if (b->ba != 0) return 1;
    if (a->b9 != 0) {
        if (b->ba != 0) return 1;
        return -1;
    }
    if (b->b9 != 0) {
        if (a->ba != 0) return -1;
        return 1;
    }
    if (a->h4 > b->h4) return -1;
    if (a->h4 < b->h4) return 1;
    if (a->id < b->id) return -1;
    return 1;
}
