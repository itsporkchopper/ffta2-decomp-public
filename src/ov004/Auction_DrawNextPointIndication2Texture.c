#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G gAuction;
extern void UiTexture_DrawFullTexture(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);

void Auction_DrawNextPointIndication2Texture(u8 *self, s32 a, s32 b, s32 c)
{
    u32 v = *(u32 *)(gAuction.q + 0x58);
    if (v == 0) return;
    UiTexture_DrawFullTexture(v, a, b, c, 0, 1, 0x1f, *(u32 *)(self + 0x44));
}
