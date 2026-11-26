#include "types.h"

typedef struct { u8 p[9]; u8 f : 3; } T;
extern T *Wireless_GetSharedData(s32 i);
extern void Wireless_SetPhase(s32 a);

void Wireless_PollParentHandshakeReady(void)
{
    if (Wireless_GetSharedData(0)->f == 1) {
        Wireless_SetPhase(6);
    }
}
