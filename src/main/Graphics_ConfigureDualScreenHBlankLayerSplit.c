#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g; } G;
extern G data_02129960;
extern s32 DualScreen3D_IsEnabled(void);
void Graphics_ConfigureDualScreenHBlankLayerSplit(u32 p, u32 a, u32 b)
{
    if (DualScreen3D_IsEnabled() == 0 || p == 0) {
        data_02129960.b = 0;
        return;
    }
    data_02129960.b = 1;
    data_02129960.a = a;
    data_02129960.g = b;
}
