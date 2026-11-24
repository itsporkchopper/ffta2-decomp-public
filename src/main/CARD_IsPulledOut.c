#include "types.h"
extern struct { u32 f0; u32 f4; } data_02121380;
u32 CARD_IsPulledOut(void) {
    return data_02121380.f0;
}
