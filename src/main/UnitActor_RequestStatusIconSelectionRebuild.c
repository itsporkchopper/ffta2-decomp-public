#include "types.h"

typedef struct G { u8 pad[0x1b2]; u8 flag : 1; } G;
extern G data_021316ec;

void UnitActor_RequestStatusIconSelectionRebuild(void)
{
    data_021316ec.flag = 1;
}
