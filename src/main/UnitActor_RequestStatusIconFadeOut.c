#include "types.h"
typedef struct { u8 pad[0x1b0]; u8 b1b0; } G;
extern G data_021316ec;
void UnitActor_RequestStatusIconFadeOut(void)
{
    data_021316ec.b1b0 = 1;
}
