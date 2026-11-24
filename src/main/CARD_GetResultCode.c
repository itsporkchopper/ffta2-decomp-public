#include "types.h"
typedef struct { u32 *f0; } G;
extern G gCardCommonAndThreadStack;
u32 CARD_GetResultCode(void) {
    return *gCardCommonAndThreadStack.f0;
}
