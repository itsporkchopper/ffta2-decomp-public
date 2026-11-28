#include "types.h"
typedef struct B { u8 pad[0x28]; s32 f28; } B;
typedef struct A { u8 pad[8]; B *f8; } A;
s32 BattleScriptNative_GetActionSelectionArgument(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    *(s32 *)(vmView + 0x208) = (*(A **)(vmView + 0x2d0))->f8->f28;
    return 2;
}
