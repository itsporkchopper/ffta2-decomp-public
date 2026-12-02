#include "types.h"

typedef struct {
    u64 state;
    u64 multiplier;
    u64 increment;
} RandLcgState;

typedef char RandLcgStateSizeCheck[(sizeof(RandLcgState) == 24) ? 1 : -1];

RandLcgState gRandLcgState;
