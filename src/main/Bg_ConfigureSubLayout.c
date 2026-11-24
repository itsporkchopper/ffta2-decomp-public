#include "types.h"
extern void GXS_SetGraphicsMode(u32);
#define D (*(vu32 *)0x04001000)
#define BG(n) (*(vu16 *)(0x04001008 + (n) * 2))
#define SETUP(p0, p1, p2, p3, v0, v1, v2, v3) \
    GXS_SetGraphicsMode(0); \
    D = (D & 0xffcfffef) | 0x10; \
    D = (D & ~0x1f00) | 0x1f00; \
    D = D & ~0xe000; \
    BG(0) = (BG(0) & ~3) | (p0); BG(0) = BG(0) & ~0x40; \
    BG(1) = (BG(1) & ~3) | (p1); BG(1) = BG(1) & ~0x40; \
    BG(2) = (BG(2) & ~3) | (p2); BG(2) = BG(2) & ~0x40; \
    BG(3) = (BG(3) & ~3) | (p3); BG(3) = BG(3) & ~0x40; \
    BG(0) = (BG(0) & 0x43) | (v0); \
    BG(1) = (BG(1) & 0x43) | (v1); \
    BG(2) = (BG(2) & 0x43) | (v2); \
    BG(3) = (BG(3) & 0x43) | (v3)
void Bg_ConfigureSubLayout(u32 mode) {
    switch (mode) {
    case 0:
        SETUP(3, 0, 2, 0, 0x4, 0x10c, 0xc214, 0x861c);
        break;
    case 1:
        SETUP(3, 2, 1, 0, 0x84, 0x184, 0x214, 0x314);
        break;
    case 3:
        SETUP(3, 2, 1, 0, 0x4, 0x10c, 0x204, 0x31c);
        break;
    case 2:
        SETUP(2, 0, 3, 1, 0x4, 0x10c, 0x204, 0x31c);
        break;
    case 4:
        SETUP(3, 0, 2, 1, 0x4, 0x10c, 0x204, 0x4314);
        break;
    case 5:
        SETUP(3, 2, 1, 0, 0x84, 0x10c, 0x294, 0x31c);
        break;
    }
}
