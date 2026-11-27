#include "types.h"

typedef struct { u32 fn; u32 flag; u32 arg; } Ent;
extern Ent OSi_IrqCallbackInfo[];
extern u32 gOsIrqHandlerTable[];

void OS_SetIrqFunction(u32 mask, u32 val)
{
    s32 i;
    for (i = 0; i < 0x16; i++) {
        if (mask & 1) {
            Ent *e = 0;
            if (i >= 8 && i <= 11) {
                e = &OSi_IrqCallbackInfo[i - 8];
            } else if (i >= 3 && i <= 6) {
                e = &OSi_IrqCallbackInfo[i + 1];
            } else {
                gOsIrqHandlerTable[i] = val;
            }
            if (e != 0) {
                e->fn = val;
                e->arg = 0;
                e->flag = 1;
            }
        }
        mask >>= 1;
    }
}
