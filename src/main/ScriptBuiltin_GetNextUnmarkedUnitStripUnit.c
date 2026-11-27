#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 MenuGraphics_FindNextUnmarkedUnitStripUnit(void);
s32 ScriptBuiltin_GetNextUnmarkedUnitStripUnit(S *s)
{
    s->f208 = MenuGraphics_FindNextUnmarkedUnitStripUnit();
    return 2;
}
