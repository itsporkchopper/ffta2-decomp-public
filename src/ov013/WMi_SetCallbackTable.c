#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 f18[1];
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

extern G gWirelessDriverState;

void WMi_SetCallbackTable(s32 a, u32 callbackTable)
{
    gWirelessDriverState.p->f18[a] = callbackTable;
}
