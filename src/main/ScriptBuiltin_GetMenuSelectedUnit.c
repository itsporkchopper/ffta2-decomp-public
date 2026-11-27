#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 MenuGraphics_GetSelectedUnit(void);
s32 ScriptBuiltin_GetMenuSelectedUnit(S *self)
{
    self->f208 = MenuGraphics_GetSelectedUnit();
    return 2;
}
