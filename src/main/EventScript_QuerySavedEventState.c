#include "types.h"

extern u16 EventScript_GetSavedEventState(void);

u16 EventScript_QuerySavedEventState(void)
{
    return EventScript_GetSavedEventState();
}
