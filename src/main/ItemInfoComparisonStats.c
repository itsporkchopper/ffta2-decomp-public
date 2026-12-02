#include "types.h"

typedef struct {
    u16 firstValue;
    u16 secondValue;
} ItemInfoComparisonStatPair;

typedef union {
    s16 values[8];
    ItemInfoComparisonStatPair pairs[4];
} ItemInfoComparisonStatStorage;

ItemInfoComparisonStatStorage gItemInfoComparisonStats;
