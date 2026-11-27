#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct S { u8 pad[0x34]; void *p; } S;
extern S *gAuctionSub;
extern void Text_SetWindowResumeRequest(s32);
extern s32 Obj_GetStateById(void *);

void AuctionSub_WaitMessageState(C *c, s32 a)
{
    Text_SetWindowResumeRequest(1);
    for (;;) {
        if (a == Obj_GetStateById(gAuctionSub->p)) return;
        c->cb(1);
    }
}
