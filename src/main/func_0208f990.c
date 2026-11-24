#include "types.h"
typedef struct { u32 p[3]; s32 f0c; } G;
extern G *data_0212eea8;
extern s32 Map_IsLoaded(void);
extern void Scene3D_DrawScreenLayers(void);
void func_0208f990(void)
{
    if (Map_IsLoaded() == 0) return;
    if (((data_0212eea8->f0c << 25) >> 31) == 0) return;
    Scene3D_DrawScreenLayers();
}
