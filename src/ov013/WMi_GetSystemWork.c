#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    void *p;
} G;

extern G gWirelessDriverState;

void *WirelessDriver_GetWork(void)
{
    return gWirelessDriverState.p;
}
