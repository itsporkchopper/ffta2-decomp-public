#include "types.h"

typedef struct { u8 b0; u8 pad[3]; s32 f4; } E9C;
extern E9C data_0212ee9c;

s32 PartyMenu_GetInitialSelectedUnit(void)
{
    return data_0212ee9c.f4;
}
