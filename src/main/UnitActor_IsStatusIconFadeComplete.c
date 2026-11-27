#include "types.h"

typedef struct G { u8 pad[0x1b0]; u8 f1b0; s8 f1b1; } G;
extern G data_021316ec;

BOOL UnitActor_IsStatusIconFadeComplete(void)
{
    u32 v = data_021316ec.f1b0;
    if (v == 1) {
        return data_021316ec.f1b1 == 1;
    }
    return v != 2;
}
