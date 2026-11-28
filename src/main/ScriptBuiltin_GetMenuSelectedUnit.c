#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 MenuGraphics_GetSelectedUnit(void);
s32 ScriptBuiltin_GetMenuSelectedUnit(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    self->f208 = MenuGraphics_GetSelectedUnit();
    return 2;
}
