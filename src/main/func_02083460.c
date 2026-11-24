#include "types.h"
typedef struct { u32 a, b; } G;
extern G gGraphicsTransferState;
void func_02083460(u32 v)
{
    gGraphicsTransferState.b = v;
}
