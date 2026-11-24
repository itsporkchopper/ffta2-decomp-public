#include "types.h"
typedef struct { u32 *f0; } G;
extern G data_02120b20;
u32 CARD_GetResultCode(void) {
    return *data_02120b20.f0;
}
