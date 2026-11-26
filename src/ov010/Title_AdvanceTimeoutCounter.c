#include "types.h"

typedef struct {
    u8 pad[0x140];
    s32 timeoutCounter;
} TitleTimeoutContextAccess;

extern TitleTimeoutContextAccess *gTitle;

void Title_AdvanceTimeoutCounter(void)
{
    gTitle->timeoutCounter++;
    if (gTitle->timeoutCounter >= 0x1824) {
        gTitle->timeoutCounter = 0x1824;
    }
}
