#include "types.h"

typedef struct {
    u8 pad[0xc];
    u8 *f0c;
} G;

extern G gMenuGraphicsSubScreenMenuSpriteResource;
extern void MenuGraphics_DrawSubSprites(s32 a, u8 *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

void MenuGraphics_DrawSubDecimalDigits(u32 a, s16 b, s16 c, s16 d, u8 e, u8 f, s32 g)
{
    u8 i;
    u8 j;
    u32 p;
    s32 q = -1;

    i = 0;
    goto ocond;
obody:
    p = 10;
    j = 0;
    goto icond;
ibody:
    p = p * 10;
    j++;
icond:
    if (j < i) goto ibody;
    if (a >= p / 10 || f != 0 || (i == 0 && a == 0)) {
        MenuGraphics_DrawSubSprites(q, gMenuGraphicsSubScreenMenuSpriteResource.f0c + ((a % p) * 10 / p + 0x10) * 8, (s16)(b - d * i), c, 0, 0, g, 0);
    }
    i++;
ocond:
    if (i < e) goto obody;
}
