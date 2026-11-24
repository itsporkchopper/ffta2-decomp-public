#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 f18;
} T;

extern T data_02120a0c;
extern u32 data_02120a24;
extern s32 func_02008b84(void);
extern void PXIi_HandlerRecvFifoNotEmpty(void);

void PMi_WaitBusy(void)
{
    u32 *q = &data_02120a24;
    if (data_02120a0c.f18 == 0) {
        return;
    }
    do {
        if (func_02008b84() == 0x80) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    } while (*q != 0);
}
