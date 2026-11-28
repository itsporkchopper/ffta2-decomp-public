#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 Battle_HasPendingCurrentUnitSet(void);
s32 ScriptBuiltin_HasPendingCurrentUnitSet(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = Battle_HasPendingCurrentUnitSet();
    return 2;
}
