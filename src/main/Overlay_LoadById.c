#include "types.h"
extern void Overlay_UnloadCurrent(void);
extern s32 Overlay_LoadAndStartImage(u32 a, u32 b);
s32 Overlay_LoadById(s32 n, s32 f) { if (n == -1) { return -1; } if (f != 0) { Overlay_UnloadCurrent(); } return Overlay_LoadAndStartImage(0, n); }
