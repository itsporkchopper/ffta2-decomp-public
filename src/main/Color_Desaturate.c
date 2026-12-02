#include "types.h"
extern u32 Color_GetGrayLevel(u32 color);
extern u16 Color_BlendBgr555(u32 startColor, u32 endColor, s32 strength);
u16 Color_Desaturate(u32 c, s32 strength)
{
    u32 g = Color_GetGrayLevel(c);
    return Color_BlendBgr555(c, (u16)(g | (g << 5) | (g << 10)), strength);
}
