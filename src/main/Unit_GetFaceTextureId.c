#include "types.h"
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 Unit_GetDataProperty(u32 a, u32 b);
static inline s32 chk(u32 p) { return (Unit_GetProperty(p, 8) & 1) != 0; }
u32 Unit_GetFaceTextureId(u32 p)
{
    if (p == 0) return 0;
    return Unit_GetDataProperty(p, chk(p) ? 0x50 : 0x4f);
}
