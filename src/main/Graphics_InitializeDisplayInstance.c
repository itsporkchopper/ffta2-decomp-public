#include "types.h"
typedef struct { u16 p[3]; u16 h6; } H;
extern void Graphics_QueueDisplayTextureUpload(void *h, u32 x);
extern void Graphics_QueueDisplayPaletteUpload(void *h, u32 x);
extern void Graphics_BuildDisplayInstanceNodes(u32 *o, u32 x);
void Graphics_InitializeDisplayInstance(u32 *o, u32 a, H *h, u32 c, u32 d)
{
    o[1] = a;
    o[0] = (u32)h;
    o[2] = (u32)(o + 8);
    o[5] = d;
    o[4] = c;
    Graphics_QueueDisplayTextureUpload(h, c);
    Graphics_QueueDisplayPaletteUpload(h, o[5]);
    Graphics_BuildDisplayInstanceNodes(o, d + h->h6 * 16);
}
