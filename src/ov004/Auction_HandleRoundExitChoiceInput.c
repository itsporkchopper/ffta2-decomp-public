#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct { s32 a; s32 pad[4]; s32 b; } E;
typedef struct { u8 pad0[0x9a0]; s32 f9a0; u8 pad1[0xa58 - 0x9a4]; E ents[32]; } D0;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct { u8 pad0[0x9a0]; s32 f9a0; u8 pad1[0xd58 - 0x9a4]; s32 d58; s32 d5c; u8 pad2[0xd84 - 0xd60]; s32 d84; } D;
typedef struct { u8 *p; u32 b; D *d; } G;

extern G gAuction;
extern void Auction_UnregisterInputHitRects(void);
extern void Auction_SetSpriteUpdatesPaused(s32);
extern void Task_Pause(s32);
extern void Task_Resume(s32);
extern void MenuGraphics_SetKeyedVisualTasksPaused(s32);
extern s32 Auction_ShowRoundExitChoiceMessage(C *, s32, s32);
extern void Efx_RequestHandleRelease(s32);
extern void Auction_WaitForBidderTaskListEmpty(C *);
extern void Auction_RegisterInputHitRects(void);

s32 Auction_HandleRoundExitChoiceInput(C *a, u32 keys)
{
    s32 r;
    s32 i;
    if (!(keys & 8)) return 0;
    Auction_UnregisterInputHitRects();
    Auction_SetSpriteUpdatesPaused(1);
    gAuction.d->f9a0 = 1;
    Task_Pause(gAuction.d->d58);
    Task_Pause(gAuction.d->d5c);
    i = 0;
    goto c1;
b1:
    {
        s32 off = i * 0x18;
        E *e0 = ((D0 *)gAuction.d)->ents;
        s32 h = ((E *)((u8 *)e0 + off))->a;
        if (h != 0) Task_Pause(h);
    }
    i++;
c1:
    if (i < 32) goto b1;
    MenuGraphics_SetKeyedVisualTasksPaused(1);
    r = Auction_ShowRoundExitChoiceMessage(a, 0xabe5, 0x40);
    Auction_SetSpriteUpdatesPaused(0);
    gAuction.d->f9a0 = 0;
    Task_Resume(gAuction.d->d58);
    Task_Resume(gAuction.d->d5c);
    MenuGraphics_SetKeyedVisualTasksPaused(0);
    if (r != 0) {
        if (gAuction.d->d84 != 0) {
            Efx_RequestHandleRelease(gAuction.d->d84);
            gAuction.d->d84 = 0;
        }
        a->cb(2);
        i = 0;
        goto c2;
b2:
        {
            s32 off = i * 0x18;
            D0 *d = (D0 *)((u8 *)gAuction.d + off);
            if (d->ents[0].a != 0) {
                d->ents[0].b = 1;
                Task_Resume(((D0 *)((u8 *)gAuction.d + off))->ents[0].a);
            }
        }
        i++;
c2:
        if (i < 32) goto b2;
        Auction_WaitForBidderTaskListEmpty(a);
    } else {
        i = 0;
        goto c3;
b3:
        {
            s32 off = i * 0x18;
        E *e0 = ((D0 *)gAuction.d)->ents;
        s32 h = ((E *)((u8 *)e0 + off))->a;
            if (h != 0) Task_Resume(h);
        }
        i++;
c3:
        if (i < 32) goto b3;
    }
    *(s32 *)((u8 *)gAuction.d + 0x9f0) = r;
    Auction_RegisterInputHitRects();
    return r;
}
