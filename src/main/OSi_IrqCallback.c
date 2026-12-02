#include "os_irq_callback_records.h"

typedef char OsIrqCallbackRecordSize[(sizeof(OsIrqCallbackRecord) == 0xc) ? 1 : -1];

// linker-alias: gOsIrqCallbackEnableView OSi_IrqCallbackInfo 0x4 .bss
// linker-alias: gOsIrqCallbackArgumentView OSi_IrqCallbackInfo 0x8 .bss
// linker-alias: gOsTimerIrqCallbacks OSi_IrqCallbackInfo 0x30 .bss
// linker-alias: gOsTimerFirstIrqCallbackEnabled OSi_IrqCallbackInfo 0x34 .bss
// linker-alias: gOsTimerFirstIrqCallbackArgument OSi_IrqCallbackInfo 0x38 .bss
// linker-alias: gOsTimerIrqCallbacksAfterFirst OSi_IrqCallbackInfo 0x3c .bss
OsIrqCallbackRecord OSi_IrqCallbackInfo[OS_IRQ_CALLBACK_COUNT];

/* The other two dispatch loads use bases at the corresponding fields. */
typedef struct {
    u32 value;
    u32 stridePadding[2];
} OsIrqCallbackWordView;
extern OsIrqCallbackWordView gOsIrqCallbackEnableView[];
extern OsIrqCallbackWordView gOsIrqCallbackArgumentView[];
u16 OSi_IrqCallbackInfoIndex[OS_IRQ_CALLBACK_COUNT] = { 8, 9, 10, 11, 3, 4, 5, 6 };
extern u8 gOsIrqHandlerTable[];
extern void OS_DisableIrqMask(u32);
void OSi_IrqCallback(u32 i)
{
    void (*fn)(u32);
    u32 m;
    u32 sh;
    sh = OSi_IrqCallbackInfoIndex[i];
    m = 1 << sh;
    fn = OSi_IrqCallbackInfo[i].function;
    OSi_IrqCallbackInfo[i].function = 0;
    if (fn != 0) {
        fn(gOsIrqCallbackArgumentView[i].value);
    }
    ((u32 *)gOsIrqHandlerTable)[0xffe] |= m;
    if (gOsIrqCallbackEnableView[i].value == 0) {
        OS_DisableIrqMask(m);
    }
}
