#include "types.h"
extern struct { u32 pad[4]; void *p; } data_0212eff8;
void *EventScript_GetChoiceFaceTexture(void)
{
    return data_0212eff8.p;
}
