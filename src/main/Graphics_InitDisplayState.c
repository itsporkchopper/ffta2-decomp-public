#include "types.h"

extern void Graphics_ConfigureDisplayLayout(u32 layoutMode);
extern void G3X_Init(void);
extern void G3X_SetFog(u32 a, u32 b, u32 c, u32 d);
extern void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 polygonId, u32 fogEnabled);
extern u32 Graphics_GetProjectionMatrixStorage(void);
extern void G3i_PerspectiveW_(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 buf);

void Graphics_InitDisplayState(void)
{
    *(vu16 *)0x04000304 &= ~0x8000;
    Graphics_ConfigureDisplayLayout(0);
    G3X_Init();
    *(vu16 *)0x04000060 = (*(vu16 *)0x04000060 & 0xffffcffd) | 2;
    *(vu16 *)0x04000060 = (*(vu16 *)0x04000060 & ~0x3000) | 0x10;
    *(vu16 *)0x04000050 = 0;
    *(vu16 *)0x04000060 = (*(vu16 *)0x04000060 & ~0x3000) | 0x8;
    G3X_SetFog(1, 0, 10, 0x7fff);
    *(vu32 *)0x04000540 = 2;
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    *(vu32 *)0x04000580 = 0xbfff0000;
    G3i_PerspectiveW_(0x800, 0xddb, 0x1555, 0x1000, 0x190000, 0x1000, 1, Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x0400044c = 0;
}
