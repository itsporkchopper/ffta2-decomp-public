#include "types.h"
typedef struct { u32 w[16]; } Blk64;
extern BOOL DualScreen3D_IsEnabled(void);
extern BOOL DualScreen3D_GetSwapParity(void);
extern void G3i_OrthoW_(u32 a, u32 b, s32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);
extern Blk64 gGraphicsProjectionScratchMatrix;
extern Blk64 gGraphicsDefaultProjectionMatrix;
Blk64 *Graphics_GetProjectionMatrix(void)
{
    if (DualScreen3D_IsEnabled()) {
        if (!DualScreen3D_GetSwapParity()) {
            G3i_OrthoW_(0x2400, 0xc00, -0x1000, 0x1000, 0, 0x80000, 0x1000, 1, (u32)&gGraphicsProjectionScratchMatrix);
        } else {
            gGraphicsProjectionScratchMatrix = gGraphicsDefaultProjectionMatrix;
        }
        return &gGraphicsProjectionScratchMatrix;
    }
    return &gGraphicsDefaultProjectionMatrix;
}
