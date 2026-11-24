#include "types.h"
extern u32 Color_GetGrayLevel(u32 c);
extern u16 Color_BlendBgr555(u32 a, u32 b, s32 t);
u16 Color_Desaturate(u32 c, s32 t)
{
    u32 g = Color_GetGrayLevel(c);
    return Color_BlendBgr555(c, (u16)(g | (g << 5) | (g << 10)), t);
}
