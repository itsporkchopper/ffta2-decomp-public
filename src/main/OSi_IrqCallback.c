#include "types.h"

typedef struct { u32 v; u32 p1; u32 p2; } W;
extern W OSi_IrqCallbackInfo[];
extern W gOsIrqCallbackEnableView[];
extern W gOsIrqCallbackArgumentView[];
extern u16 OSi_IrqCallbackInfoIndex[];
extern u8 gOsIrqHandlerTable[];
extern void OS_DisableIrqMask(u32);
void OSi_IrqCallback(u32 i)
{
    void (*fn)(u32);
    u32 m;
    u32 sh;
    sh = OSi_IrqCallbackInfoIndex[i];
    m = 1 << sh;
    fn = (void (*)(u32))OSi_IrqCallbackInfo[i].v;
    OSi_IrqCallbackInfo[i].v = 0;
    if (fn != 0) {
        fn(gOsIrqCallbackArgumentView[i].v);
    }
    ((u32 *)gOsIrqHandlerTable)[0xffe] |= m;
    if (gOsIrqCallbackEnableView[i].v == 0) {
        OS_DisableIrqMask(m);
    }
}
