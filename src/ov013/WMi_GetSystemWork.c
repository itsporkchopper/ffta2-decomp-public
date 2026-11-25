#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    void *p;
} G;

extern G gWirelessDriverState;

void *WMi_GetSystemWork(void)
{
    return gWirelessDriverState.p;
}
