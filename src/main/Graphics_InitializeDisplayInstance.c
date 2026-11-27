#include "types.h"
typedef struct { u16 p[3]; u16 h6; } H;
extern void func_020e8b7c(void *h, u32 x);
extern void func_020e8ba8(void *h, u32 x);
extern void Graphics_BuildDisplayInstanceNodes(u32 *o, u32 x);
void Graphics_InitializeDisplayInstance(u32 *o, u32 a, H *h, u32 c, u32 d)
{
    o[1] = a;
    o[0] = (u32)h;
    o[2] = (u32)(o + 8);
    o[5] = d;
    o[4] = c;
    func_020e8b7c(h, c);
    func_020e8ba8(h, o[5]);
    Graphics_BuildDisplayInstanceNodes(o, d + h->h6 * 16);
}
