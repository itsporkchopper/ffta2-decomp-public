#include "types.h"
extern void Mem_Free(void *);
typedef struct T { u8 pad[0x124]; void *units; } T;
s32 BattleScriptNative_DestroyUnitList(u8 *vm)
{
    T *context = *(T **)(vm + 0x2d0);
    if (context->units != 0) {
        Mem_Free(context->units);
        context->units = 0;
    }
    return 2;
}
