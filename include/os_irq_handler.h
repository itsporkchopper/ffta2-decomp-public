#ifndef FFTA2_OS_IRQ_HANDLER_H
#define FFTA2_OS_IRQ_HANDLER_H

#include "types.h"

typedef void (*OsIrqHandler)(void);
typedef char OsIrqHandlerSizeCheck[(sizeof(OsIrqHandler) == 4) ? 1 : -1];

extern OsIrqHandler gOsIrqHandlerTable[22];

#endif
