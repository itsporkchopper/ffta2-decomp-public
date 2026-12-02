#include "types.h"

extern u8 EventScript_GetLastWindowChoiceIndex(void);

u8 EventScript_QueryLastWindowChoiceIndex(void)
{
    return EventScript_GetLastWindowChoiceIndex();
}
