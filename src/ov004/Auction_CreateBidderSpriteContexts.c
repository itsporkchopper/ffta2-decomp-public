#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*fn)(int); } O;
typedef struct { u16 a; u16 b; u32 c; u32 h; } E;

extern void Auction_ResetBidderSpriteStates(void);
extern int func_020e8b6c(void);
extern int UnitData_GetProperty(int, int, int);
extern u32 Auction_CreateSpriteContext(u32, u32);
extern void func_ov004_0213398c(u32, int, int, int);
extern void Auction_QueueSpriteAnimationCommand(u32, int, int, int, int);
extern int Auction_IsSpriteCommandQueueEmpty(u32);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void Auction_CreateBidderSpriteContexts(O *o, int i)
{
    int rb;
    int ra;
    int y;
    E *e = (E *)(gAuction.p + 0xa10);
    E *q;

    Auction_ResetBidderSpriteStates();
    y = 0x90 - ((func_020e8b6c() - 1) * 0x30) / 2;
    i = 1;
    goto c1;
b1:
    q = &e[i];
    q->b = e[i].a = 1;
    {
        int c = *(s8 *)(gAuction.p + i * 0x118 + 0x127);
        if (c == 0x20) {
            ra = UnitData_GetProperty(1, 0, 0x57);
            rb = UnitData_GetProperty(1, 0, 0x53);
        } else {
            rb = *(u8 *)(*(u8 **)(gAuction.p + 0x958) + c * 0x30 + 0x2d);
            ra = UnitData_GetProperty(0, rb, 0x58);
            rb = UnitData_GetProperty(0, rb, 0x55);
        }
    }
    rb = Auction_CreateSpriteContext((u16)rb, (u16)ra);
    e[(u32)i].h = rb;
    func_ov004_0213398c(rb, (s16)y, 0x94, -100);
    Auction_QueueSpriteAnimationCommand(rb, q->a, 2, 0, 1);
    y = (s32)((u32)y + 0x30u);
    i++;
c1:
    if (i < func_020e8b6c()) goto b1;
    for (;;) {
        y = 1;
        i = 1;
        goto c2;
b2:
        if (Auction_IsSpriteCommandQueueEmpty(e[i].h) == 1) y++;
        i++;
c2:
        if (i < func_020e8b6c()) goto b2;
        if (y == func_020e8b6c()) return;
        o->fn(1);
    }
}
