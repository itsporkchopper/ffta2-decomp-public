#include "types.h"

extern u32 SpriteAnim_GetPaletteData(void *a, u8 *b, u32 *out);
extern void func_020486b0(void *a, u32 out, u32 c, u32 d, u32 n);
extern void func_0203dc10(u8 *b);

void func_020405dc(void *a, u8 *b, u32 c, u32 d)
{
    u32 out;
    void *q;
    u32 n = SpriteAnim_GetPaletteData(a, b, &out) >> 1;
    if (n == 0 || (q = *(void **)(b + 0x14c)) == 0) {
        return;
    }
    func_020486b0(q, out, c, d, n);
    func_0203dc10(b);
}
