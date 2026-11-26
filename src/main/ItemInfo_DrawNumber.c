#include "types.h"
#pragma opt_loop_invariants off

typedef struct { u8 pad[0xc]; u32 fc; } G;
extern G gItemInfoSpriteLoad;

extern void MenuGraphics_DrawSubSprites(s32 a, u32 b, s32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
extern u64 _u32_div_f(u32 a, u32 b);

void ItemInfo_DrawNumber(u32 a, s16 b, u32 c, s32 d, u32 e, s32 f, u32 g, u32 h, u32 i, u32 j, u32 k)
{
    u32 base;
    u8 n;
    u8 m;
    u32 pw;
    u32 digit;
    u64 quotient_remainder;

    if (a != 0 && b == 0) return;
    if (h != 0) base = 4;
    else base = 0xe;
    if (a != 0 && b > 0) {
        i = 5;
    } else if (a != 0 && b < 0) {
        b *= -1;
        i = 6;
    }
    if (b > 0x3e7) {
        if (k != 0) {
            n = 0;
            b = 0;
            goto c1;
b1:
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.fc + 0x1e8, (s16)(d - f * (u32)n), e, j, 0, i, 0);
            n = (u8)(n + 1);
c1:
            if (n < c) goto b1;
            return;
        }
        b = 0x3e7;
    }
    n = 0;
    goto c2;
b2:
    pw = 10;
    m = 0;
    goto c3;
b3:
    pw = pw * 10;
    m = (u8)(m + 1);
c3:
    if (m < n) goto b3;
    if ((u32)b >= pw / 10 || g != 0 || (n == 0 && b == 0)) {
        quotient_remainder = _u32_div_f((u32)b, pw);
        digit = (u32)_u32_div_f((u32)(quotient_remainder >> 32) * 10, pw);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.fc + (base + digit) * 8, (s16)(d - f * (u32)n), e, j, 0, i, 0);
    } else if (a != 0 && i == 5) {
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.fc + 0xc0, (s16)(d - f * (u32)n), e, j, 0, i, 0);
        return;
    } else {
        if (a == 0) return;
        if (i != 6) return;
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.fc + 0xc8, (s16)(d - f * (u32)n), e, j, 0, i, 0);
        return;
    }
    n = (u8)(n + 1);
c2:
    if (n < c) goto b2;
}
