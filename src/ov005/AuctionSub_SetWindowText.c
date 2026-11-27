#include "types.h"

typedef struct S { u8 pad[0x34]; void *p; } S;
extern S *gAuctionSub;
extern void Obj_ClearWindowTextById(void *);
extern void Msg_CopyRecord(u16, void *);
extern void Obj_ExchangeMessageTextModeById(void *, s32);
extern void Obj_SetWindowTextById(void *, void *);

void AuctionSub_SetWindowText(u32 a, s32 b)
{
    u8 buf[16];
    Obj_ClearWindowTextById(gAuctionSub->p);
    Msg_CopyRecord(a, buf);
    Obj_ExchangeMessageTextModeById(gAuctionSub->p, b != 0 ? 1 : 0);
    Obj_SetWindowTextById(gAuctionSub->p, buf);
}
