#include "types.h"
extern u32 gGraphicsHeapGlyphUploadCursor;
extern u32 gGraphicsHeapRuntimeState[];
void GraphicsHeap_SetGlyphUploadLinearBuffer(u32 a, u32 n) { u32 e = a + n; gGraphicsHeapGlyphUploadCursor = a; gGraphicsHeapRuntimeState[2] = e; }
