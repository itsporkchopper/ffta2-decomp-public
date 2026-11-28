#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 UnitSelection_IsIdle(void);
s32 ScriptBuiltin_IsUnitSelectionIdle(void *vmContext, u32 functionId)
{
    S *s = vmContext;
    s->f208 = UnitSelection_IsIdle();
    return 2;
}
