#include "types.h"
typedef struct { u16 n; u16 pad; u8 d[1]; } B;
extern s32 PackedResource_FindNode(void *a, s32 b);
extern B *PackedResource_GetEntry(void *a, s32 x);
extern s32 SpriteResource_AllocBuffer(void *c, u32 n);
extern void MI_UncompressLZ8(void *d, s32 n);
u32 SpriteResource_DecodeArchiveEntry(void *c, void *a, s32 b, s32 *out, B **outb)
{
    B *p;
    s32 x = PackedResource_FindNode(a, b);
    if (x == 0) return 0;
    p = PackedResource_GetEntry(a, x);
    if (outb != 0) *outb = p;
    *out = SpriteResource_AllocBuffer(c, p->n);
    MI_UncompressLZ8(p->d, *out);
    return p->n;
}
