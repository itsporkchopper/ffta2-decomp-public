#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*cb)(int); } A;
typedef struct {
    u16 a;
    u16 b;
    u8 c;
    u8 d;
    u16 pad;
    s32 e;
} E;

extern int Auction_GetBidderListCount(void);
extern int UiObj_GetNominalPostElementZBase(u32);
extern int UnitData_GetProperty(int, int, int);
extern void Auction_ResetBidderSpriteStates(void);
extern int Auction_CreateSpriteContext(u16, u16);
extern void Auction_SetSpriteProjectedPosition(int, s16, s16, s16);
extern void Auction_SetSpritePolygonId(int, int);
extern void Auction_QueueSpriteAnimationCommand(int, int, int, int, int);
extern int Auction_IsSpriteCommandQueueEmpty(int);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_propagation off
void Auction_InitializeBidderDisplaySprites(A *arg)
{
    int base;
    int a;
    int cnt;
    int x;
    E *e;
    int i;
    int cls;

    e = (E *)(gAuction.p + 0xa10);
    Auction_ResetBidderSpriteStates();
    base = UiObj_GetNominalPostElementZBase(*(u32 *)(gAuction.p + 0x34));
    i = 0;
    goto c1;
b1:
    cls = *(s8 *)(gAuction.p + i * 0x118 + 0x127);
    if (cls == 0x20) {
        a = UnitData_GetProperty(1, 0, 0x57);
        x = UnitData_GetProperty(1, 0, 0x53);
    } else {
        x = *(u8 *)(*(u8 **)(gAuction.p + 0x958) + cls * 0x30 + 0x2d);
        a = UnitData_GetProperty(0, x, 0x58);
        x = UnitData_GetProperty(0, x, 0x55);
    }
    x = Auction_CreateSpriteContext(x, a);
    a = i * 12;
    *(s32 *)((u8 *)e + a + 8) = x;
    Auction_SetSpriteProjectedPosition(x, (s16)(((u32)(i + 1) << 31 >> 28) + 10), (s16)(i * 0x1a + 0x22), (s16)(i * 200 + base));
    Auction_SetSpritePolygonId(x, i + 0x15);
    Auction_QueueSpriteAnimationCommand(x, *(u16 *)((u8 *)e + a), 2, 0, 1);
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    for (;;) {
        cnt = 0;
        i = 0;
        goto c2;
b2:
        if (Auction_IsSpriteCommandQueueEmpty(e[i].e) == 1) cnt++;
        i++;
c2:
        if (i < Auction_GetBidderListCount()) goto b2;
        if (cnt == Auction_GetBidderListCount()) break;
        arg->cb(1);
    }
}
