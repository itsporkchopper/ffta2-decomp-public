#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } G;
extern G gMenuGraphicsControl;
s32 MenuTransition_IsIdle(void)
{
    return gMenuGraphicsControl.f8 == 0;
}
