#include "os_irq_callback_records.h"
#include "os_irq_handler.h"


void OS_SetIrqFunction(u32 mask, u32 val)
{
    s32 i;
    for (i = 0; i < 0x16; i++) {
        if (mask & 1) {
            OsIrqCallbackRecord *e = 0;
            if (i >= 8 && i <= 11) {
                e = &OSi_IrqCallbackInfo[i - 8];
            } else if (i >= 3 && i <= 6) {
                e = &OSi_IrqCallbackInfo[i + 1];
            } else {
                gOsIrqHandlerTable[i] = (OsIrqHandler)val;
            }
            if (e != 0) {
                e->function = (OsIrqCallback)val;
                e->argument = 0;
                e->enabled = 1;
            }
        }
        mask >>= 1;
    }
}
