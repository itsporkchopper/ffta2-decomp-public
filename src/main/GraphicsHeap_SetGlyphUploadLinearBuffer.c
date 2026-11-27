#include "types.h"
extern u32 data_0211cf30;
extern u32 data_0212f048[];
void GraphicsHeap_SetGlyphUploadLinearBuffer(u32 a, u32 n) { u32 e = a + n; data_0211cf30 = a; data_0212f048[2] = e; }
