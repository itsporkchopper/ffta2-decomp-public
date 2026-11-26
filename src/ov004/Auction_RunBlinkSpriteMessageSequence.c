#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;

typedef struct { u8 pad[0xa1]; u8 lo : 4; u8 f : 1; } Q;
extern Q *func_020e89a0(void);
extern void func_0201e698(void *, int, int, int, int, int, int);
extern int Auction_StartBlinkSprite(int, int, int);
extern void Auction_DeactivateBlinkSprite(int);
extern void UiObj_SetVisible(u32, int);

void Auction_RunBlinkSpriteMessageSequence(void *a)
{
    int h1;
    int h2;

    if (func_020e89a0()->f) return;
    func_0201e698(a, 0xac46, 0x20, 0, 0x10, 0, 1);
    h1 = Auction_StartBlinkSprite(0x20, 0x21, 0);
    func_0201e698(a, 0xac47, 0x20, 0, 0x20, 0, 1);
    Auction_DeactivateBlinkSprite(h1);
    h2 = Auction_StartBlinkSprite(0x22, 0x23, 0);
    func_0201e698(a, 0xac48, 0x20, 0, 0x20, 0, 1);
    Auction_DeactivateBlinkSprite(h2);
    UiObj_SetVisible(*(u32 *)(gAuction.p + 0x38), 1);
    func_0201e698(a, 0xac49, 0x20, 0, 0x20, 0, 1);
    UiObj_SetVisible(*(u32 *)(gAuction.p + 0x38), 0);
}
