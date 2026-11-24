#include "types.h"
extern struct { u32 f0; u32 f4; } gCardPulledOutState;
u32 CARD_IsPulledOut(void) {
    return gCardPulledOutState.f0;
}
