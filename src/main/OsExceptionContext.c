#include "types.h"

typedef struct {
    u32 interruptedStatus;
    u32 registers[16];
    u32 unobserved44[8];
    u32 exceptionFrameWord0;
    u32 unobserved68;
    u32 exceptionStackFlag;
    u32 handlerFrameAddress;
    u32 handlerStatus;
    u32 unobserved78;
    u32 savedProgramStatus;
} OsExceptionContext;

typedef char OsExceptionContextSizeCheck[(sizeof(OsExceptionContext) == 0x80) ? 1 : -1];

OsExceptionContext gOsExceptionContext;
