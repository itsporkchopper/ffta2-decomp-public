#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct { u16 a, b; } Pr;
typedef struct { u8 low : 4; u8 bit4 : 1; } FlagA1;
typedef struct { s32 a; s32 pad[4]; s32 b; } E;
typedef struct {
    u8 pad0[0x34];
    s32 h34;
    s32 h38;
    u8 pad1[0x60 - 0x3c];
    s32 cnt;
    u8 pad2[0x68 - 0x64];
    s32 sel;
    u8 pad3[0xcc - 0x6c];
    s32 lim;
    s32 tab[1];
    u8 pad4[0x954 - 0xd4];
    u8 *tbl;
    u8 pad5[0x96d - 0x958];
    s8 cur;
    s8 n;
    u8 flag;
    u8 pad6[0x972 - 0x970];
    s8 k;
    s8 k2;
    u8 pad7[0x9ac - 0x974];
    s32 stack[16];
    s32 sp;
    s32 f9f0;
    Pr pair[5];
    u8 pad8[0xa58 - 0xa08];
    E ents[32];
    u8 pad9[0xd58 - 0xd58];
    u8 pad10[0xd84 - 0xd58];
    s32 d84;
    u8 pad11[0xd8c - 0xd88];
    s8 sa[5];
    s8 sb[5];
} D;
typedef struct { u8 *p; u32 b; D *d; } G;
typedef struct { s16 x; s16 y; s32 p4; s32 p8; void (*cb)(s32); } C;
typedef struct { u8 pad[0x1c]; } T1;

extern G gAuction;
extern s8 data_021318a6;

extern u8 *func_020e89a0(void);
extern void Auction_InitializeRuntimeResources(C *);
extern void Auction_CreateSpriteSystem(void);
extern s32 Auction_IsSpriteSystemReady(void);
extern u8 *SaveData_GetMainBlock(void);
extern u8 *Task_Create(s32, void *, s32, s32);
extern void Auction_ProcessBidderAnimationRequestsTask(void);
extern void Auction_UploadMainGraphicsAndCreateText(C *);
extern void func_ov004_02133d98(s32);
extern void Auction_WriteSelectionStateGlyph(void);
extern void Auction_QueueMainTilemaps(void);
extern void Task_Pause(void *);
extern s32 func_ov004_0213932c(C *);
extern s32 UiObj_Create(s32, s32, void *, s32);
extern void Auction_HandleBidderDisplayMessage(void);
extern void Auction_HandleBlinkIndicatorMessage(void);
extern void Auction_InitializeBidderDisplaySprites(C *);
extern void Task_Resume(void *);
extern s32 Auction_CreateTextObject(s32, s32, s32);
extern void func_ov004_02133fb8(s32);
extern void func_020e8964(C *, s32);
extern void Auction_ShowRoundOpeningMessage(C *);
extern void Auction_RunBlinkSpriteMessageSequence(C *);
extern void Auction_RegisterInputHitRects(void);
extern s32 EventAudio_GetPlayer(s32);
extern void func_ov004_0213ce44(C *);
extern void SndPlayer_FadeVolume(s32, s32, s32);
extern void Auction_PlayRoundStartSoundTask(void);
extern void Auction_PlayRoundEndSoundTask(void);
extern void Auction_ProcessBidderStateAndCountdownTask(void);
extern s32 func_020d0f6c(s32, s32, s32);
extern void func_020d0f7c(s32, s32);
extern s32 Efx_GetHandleStatus(s32);
extern void Task_Kill(void *);
extern void Auction_PlaySound(s32);
extern void Auction_ResetBidderSchedulingState(void);
extern void Auction_InitializeBidderCountdowns(void);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, s32, s32, s32);
extern void func_020ca4ac(void);
extern void Auction_HandleBidderSlotInput(u32, u32);
extern void Auction_ProcessBidderSlotSelections(void *);
extern void Auction_UpdateRankMatchedBidderRequests(s32, void *);
extern void Auction_WriteBidderSlotTilemap(void);
extern s32 Auction_HasPendingBidderNodeMotion(void);
extern void Auction_UpdateBidderAnimationRequests(void);
extern void Auction_RunBidderRankEffects(C *);
extern void Auction_RunPendingBidderSlotEffects(C *);
extern s32 Auction_IsBidderOrderValueLimitReached(void);
extern s32 Auction_HandleRoundExitChoiceInput(C *, u32);
extern void Auction_UnregisterInputHitRects(void);
extern s32 func_020e8b6c(void);
extern void Auction_WaitForBidderTaskListEmpty(C *);
extern void Auction_BuildBidderOrderWithRandomTies(void);
extern void func_ov004_02139840(C *, s32, s32);
extern void Auction_IncrementSpecialBidderOrderCounter(void *);
extern void Auction_WaitAndReleaseBidderSpriteContexts(C *);
extern void Auction_DestroyListedUiObjects(void);
extern void UiObj_RequestDestroy(s32);
extern void func_ov004_021390e0(C *, s32, s32);
extern void func_ov004_0213cda0(void);
extern void Auction_RunProgressCounterResults(C *);
extern s32 func_020d3a5c(void);
extern s32 func_020ef450(void);
extern void SaveData_SetByteVariable(s32, s32);
extern void SaveData_SetFlag(s32, s32);
extern void Auction_DestroySpriteSystem(void);
extern void Auction_ReleaseRuntimeResources(C *);

#define DD (gAuction.d)
#define REG (*(volatile u16 *)0x4000304)

void Auction_Main(C *a)
{
    u8 b1d, b1c;
    s32 s18;
    u8 *h14;
    u16 *p10;
    u8 *h0c;
    s32 s8v;
    u8 *g;
    u32 s0;
    u32 keys, keys2;
    s32 r10;
    s32 i;
    u8 *r4;

    g = func_020e89a0();
    Auction_InitializeRuntimeResources(a);
    data_021318a6 = DD->sa[DD->k];
    Auction_CreateSpriteSystem();
    i = 1;
    goto wa;
wa1:
    a->cb(i);
wa:
    if (Auction_IsSpriteSystemReady() == 0) goto wa1;
    p10 = &DD->pair[0].a;
    {
        u32 n;
        Pr *dst;
        Pr *src;
        src = (Pr *)(SaveData_GetMainBlock() + 0x1ec + 0x2800);
        dst = (Pr *)p10;
        n = 5;
        do {
            *dst = *src;
            src++;
            dst++;
        } while (--n);
    }
    i = 0;
    DD->k = 0;
    goto cs;
bs:
    if (DD->sb[i] == 0) goto fs;
    i++;
cs:
    if (i < 5) goto bs;
fs:
    ((volatile G *)&gAuction)->d->k2 = i;
    h14 = Task_Create(6, Auction_ProcessBidderAnimationRequestsTask, 0x1000, a->x);
    Auction_UploadMainGraphicsAndCreateText(a);
    func_ov004_02133d98(data_021318a6);
    Auction_WriteSelectionStateGlyph();
    Auction_QueueMainTilemaps();
top:
    Task_Pause(h14);
    if (func_ov004_0213932c(a) != 0) goto end;
    DD->cnt = 0;
    DD->h34 = UiObj_Create(0, 0x7c, Auction_HandleBidderDisplayMessage, 0);
    if (((FlagA1 *)(g + 0xa1))->bit4 == 0) {
        DD->h38 = UiObj_Create(0, 0x80, Auction_HandleBlinkIndicatorMessage, 0);
    }
    Auction_InitializeBidderDisplaySprites(a);
    Task_Resume(h14);
    {
        s32 hh = Auction_CreateTextObject(0x3e97, 0x17, 0x16);
        DD->stack[DD->sp++] = hh;
    }
    func_ov004_02133fb8(0);
    Auction_WriteSelectionStateGlyph();
    Auction_QueueMainTilemaps();
    a->cb(4);
    func_020e8964(a, 0);
    Auction_ShowRoundOpeningMessage(a);
    Auction_RunBlinkSpriteMessageSequence(a);
    Auction_RegisterInputHitRects();
    s8v = EventAudio_GetPlayer(0);
    func_ov004_0213ce44(a);
    if (s8v != 0) {
        SndPlayer_FadeVolume(s8v, 0x3c, 0x32);
        a->cb(0x3c);
    }
    r4 = Task_Create(6, Auction_PlayRoundStartSoundTask, 0x400, a->x);
    r10 = func_020d0f6c(6, 0, 0);
    func_020d0f7c(r10, 1);
w3:
    if (Efx_GetHandleStatus(r10) == 0) {
        r10 = 0;
    } else {
        a->cb(1);
        goto w3;
    }
    Task_Kill(r4);
    a->cb(8);
    Auction_PlaySound(0x801c);
    a->cb(0x20);
    if (s8v != 0) {
        SndPlayer_FadeVolume(s8v, 0x3c, 0x64);
        a->cb(0x3c);
    }
    Auction_ResetBidderSchedulingState();
    DD->flag = 1;
    (*p10)++;
    if (*p10 > 999) *p10 = 999;
    h0c = Task_Create(6, Auction_ProcessBidderStateAndCountdownTask, 0x1000, a->x);
    Auction_InitializeBidderCountdowns();
    s18 = 0;
    a->cb(1);
loop:
    keys = Pad_GetPressed();
    keys2 = Pad_GetHeld();
    s0 = Touch_GetFlags();
    if (s0 & 5) {
        if (Touch_GetPos(&b1d, &b1c) != 0) {
            s32 x = HitRects_FindAt((u8 *)DD + 0x8dac, b1d, b1c, 4);
            s32 v = 0;
            switch (x) {
            case 2: v = 1; break;
            case 3: v = 2; break;
            case 5: v = 0x100; break;
            case 0: v = 0x400; break;
            case 1: v = 0x800; break;
            case 4:
                if (s0 & 4) {
                    v = 8;
                    func_020ca4ac();
                }
                break;
            }
            if (v != 0) {
                if (s0 & 4) keys |= v;
                else keys2 |= v;
            }
        }
    }
    Auction_HandleBidderSlotInput(keys, keys2);
    if (DD->cur < DD->lim) {
        s32 t = DD->tab[DD->cur];
        if (t >= 0 && DD->cnt == t) {
            Auction_ProcessBidderSlotSelections(p10);
            Auction_UpdateRankMatchedBidderRequests(DD->cur, p10);
            Auction_WriteBidderSlotTilemap();
            Auction_QueueMainTilemaps();
            DD->n = DD->n + 1;
            DD->d84 = func_020d0f6c(1, 0, 0);
            func_020d0f7c(DD->d84, 1);
            Auction_PlaySound(0x8018);
            Auction_UpdateBidderAnimationRequests();
w4:
            if (Auction_HasPendingBidderNodeMotion() != 0) {
                a->cb(1);
                goto w4;
            }
            Auction_RunBidderRankEffects(a);
            Auction_RunPendingBidderSlotEffects(a);
w5:
            if (Efx_GetHandleStatus(DD->d84) != 0) {
                a->cb(1);
                goto w5;
            }
            DD->d84 = 0;
            if (Auction_IsBidderOrderValueLimitReached() != 0) {
                s18 = 1;
                goto after;
            }
            if (DD->cur + 1 == DD->lim) goto after;
            DD->cur = DD->cur + 1;
            Auction_InitializeBidderCountdowns();
        }
    }
    DD->cnt++;
    {
        u8 *tb = (u8 *)DD->tbl;
        s32 lim = *(u16 *)(tb + data_021318a6 * 0x1c + 8);
        if (DD->cnt >= lim) DD->cnt = lim;
    }
    if (DD->cur + 1 != DD->lim) {
        if (Auction_HandleRoundExitChoiceInput(a, keys) != 0) {
            Auction_UnregisterInputHitRects();
            goto after;
        }
    }
    a->cb(1);
    goto loop;
after:
    if (DD->f9f0 == 0) {
        if (s18 == 0) {
            u8 *e = DD->tbl + data_021318a6 * 0x1c;
            s32 lim;
            for (;;) {
                DD->cnt++;
                lim = *(u16 *)(e + 8);
                if (DD->cnt >= lim) break;
                a->cb(1);
            }
            DD->cnt = lim;
        }
        i = 0;
        goto c6;
b6:
        *(u16 *)((u8 *)DD + i * 0xc + 0xa12) = 0;
        i++;
c6:
        if (i < func_020e8b6c()) goto b6;
        a->cb(0x1e);
        i = 0;
        goto c7;
b7:
        if (DD->ents[i].a != 0) DD->ents[i].b = 1;
        i++;
c7:
        if (i < 0x20) goto b7;
        Auction_WaitForBidderTaskListEmpty(a);
        if (s8v != 0) {
            SndPlayer_FadeVolume(s8v, 0x3c, 0x32);
            a->cb(0x3c);
        }
        Auction_UnregisterInputHitRects();
        Auction_PlaySound(0x801d);
        a->cb(0x18);
        r4 = Task_Create(6, Auction_PlayRoundEndSoundTask, 0x400, a->x);
        r10 = func_020d0f6c(7, 0, 0);
        func_020d0f7c(r10, 1);
w8:
        if (Efx_GetHandleStatus(r10) == 0) {
            r10 = 0;
        } else {
            a->cb(1);
            goto w8;
        }
        Task_Kill(r4);
        if (s8v != 0) {
            SndPlayer_FadeVolume(s8v, 0x3c, 0x64);
            a->cb(0x3c);
        }
        Auction_BuildBidderOrderWithRandomTies();
        func_ov004_02139840(a, 0, s18);
        Auction_IncrementSpecialBidderOrderCounter(p10);
        func_020e8964(a, 1);
        REG &= ~0x8000;
    }
    Auction_WaitAndReleaseBidderSpriteContexts(a);
    Auction_DestroyListedUiObjects();
    UiObj_RequestDestroy(DD->h34);
    if (DD->h38 != 0) {
        UiObj_RequestDestroy(DD->h38);
        DD->h38 = 0;
    }
    if (r10 != 0) {
w9:
        if (Efx_GetHandleStatus(r10) != 0) {
            a->cb(1);
            goto w9;
        }
    }
    a->cb(1);
    if (DD->f9f0 != 0) {
        func_ov004_021390e0(a, 0xabe7, DD->cur);
        DD->f9f0 = 0;
        func_ov004_0213cda0();
    }
    i = 0;
    goto c10;
b10:
    if (DD->ents[i].a != 0) DD->ents[i].b = 1;
    i++;
c10:
    if (i < 0x20) goto b10;
    Auction_WaitForBidderTaskListEmpty(a);
    Task_Kill(h0c);
    DD->flag = 0;
    DD->k = DD->k + 1;
    if (DD->sa[DD->k] != 0) goto top;
end:
    REG &= ~0x8000;
    Auction_UnregisterInputHitRects();
    Task_Kill(h14);
    Auction_RunProgressCounterResults(a);
    if (func_020d3a5c() == 0x172) {
        SaveData_SetByteVariable(0xc3, func_020ef450());
    }
    SaveData_SetFlag(0x3a, 1);
    SaveData_SetFlag(0x711, 1);
    SaveData_SetFlag(0x4a, 1);
    Auction_DestroySpriteSystem();
    Auction_ReleaseRuntimeResources(a);
}
