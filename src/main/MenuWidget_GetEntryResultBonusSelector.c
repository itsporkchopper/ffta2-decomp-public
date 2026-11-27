#include "types.h"
typedef struct { u8 pad[0x13c2]; u8 f; } S;
extern S *func_020bca7c();
u8 MenuWidget_GetEntryResultBonusSelector(void)
{
    return func_020bca7c()->f;
}
