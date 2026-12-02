#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#include "auction_state.h"
#include "script_vm.h"
extern AuctionControl gAuction;
extern char gAuctionCommand11ArgumentFormatStorage[];
extern const char gAuctionCommand12ArgumentFormatStorage[];
extern s8 gAuctionSelectedAreaId;
extern u8 gAuctionFirstBidderId[];

extern s32 ScriptBuiltin_DispatchGameDataOperations(void *vmContext, u32 operationCode);
extern u32 Rand_NextU32(u32 a);
extern s32 Auction_GetBidderListCount(void);
extern u32 SaveData_GetByteVariable(u32 a);
extern s32 Auction_GetAssignedBidder(s32 a);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern void Auction_BuildBidderOrderWithSlotTies(void);
extern s32 Auction_FindBidderOrderTieStart(s32 bidderId);
extern s32 Auction_FindBidderOrderIndex(s32 bidderId);
extern void Auction_BuildBidderOrderWithRandomTies(void);
extern s32 Auction_CountRemainingProgressThresholds(void);
extern s32 Auction_CountRecordProgressThresholds(s32 recordIndex);
extern s32 Auction_FindCurrentBidderIndex(void);
extern s32 Auction_FindLastActiveBidderSlot(s32 bidderIndex);
extern s32 Auction_IsBidderSlotActive(s32 a, s32 b);
extern s32 Auction_GetBidderSlotValue(s32 a, s32 b);
extern s32 Auction_FindNextActiveBidderSlot(s32 bidderIndex, s32 slotIndex);
extern s32 Auction_SelectActiveBidderSlotDescending(s32 bidderIndex, s32 lowerBound, s32 randomThreshold);
extern s32 Auction_SelectActiveBidderSlotAscending(s32 bidderIndex, s32 upperBound, s32 randomThreshold);
extern s32 Auction_FindPreviousActiveBidderSlot(s32 bidderIndex, s32 slotIndex);

#define Q (((u8 *)gAuction.runtime))
#define SLOT(i) (*(s32 *)(Q + 0x68 + (i) * 4))
#define ENT(i) (*(s32 *)(Q + 0x928 + (i) * 8))
#define SEL (*(s8 *)(Q + 0x96c))
#define TBL(i) (*(s8 *)(Q + 0x924 + (i) * 8))
#define PAT(i) (*(s8 *)(Q + 0x127 + (i) * 0x118))

s32 Auction_HandleScriptCommand(void *vmContext, u32 id)
{
    ScriptVm *vm = vmContext;
    s32 e, op, a3, a2, a1;
    s32 e2, op2, b1, b2;
    s32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, bidderIndex;

    switch (id) {
    case 0x11:
    {
        ScriptVm_ReadArguments(vm, gAuctionCommand11ArgumentFormatStorage, &e, &op, &a3, &a2, &a1);
        if (e != 0) goto fail;
        switch (op) {
        case 0:
            switch (a1) {
            case 0:
                r4 = Auction_FindCurrentBidderIndex();
                SLOT(r4) = Auction_FindLastActiveBidderSlot(r4);
                break;
            case 1:
                r4 = 4;
                r6 = Auction_FindCurrentBidderIndex();
                r10 = 0;
                goto c01;
b01:
                if (Auction_IsBidderSlotActive(r6, r10)) {
                    r4 = r10;
                    goto d01;
                }
                r10++;
c01:
                if (r10 <= 3) goto b01;
d01:
                SLOT(r6) = r4;
                break;
            case 2:
                *(u8 *)(Q + 0x970) = 1;
                break;
            default:
                break;
            }
            break;
        case 1:
            *(u8 *)(Q + 0x96c) = a1;
            break;
        case 2:
            r4 = Auction_FindCurrentBidderIndex();
            ((u8 (*)[0x118])(Q + 0x128))[r4][a3] = a1;
            break;
        case 3:
            *(s32 *)(Q + 0x974) = a1;
            break;
        case 4:
            r5 = a3;
            r4 = a1;
            r6 = Auction_FindCurrentBidderIndex();
            SLOT(r6) = 4;
            r8 = Rand_NextU32(0) % 100;
            if ((u32)r8 < *(u32 *)(Q + 0x974)) {
                if (Auction_IsBidderSlotActive(r6, r5)) SLOT(r6) = r5;
            }
            if (SLOT(r6) == 4) {
                if (Rand_NextU32(0) % 100 < r4) {
                    r4 = Auction_FindNextActiveBidderSlot(r6, r5 + 1);
                    if (r4 == 4) r4 = Auction_FindPreviousActiveBidderSlot(r6, r5 - 1);
                } else {
                    r4 = Auction_FindPreviousActiveBidderSlot(r6, r5 - 1);
                }
                SLOT(r6) = r4;
            }
            break;
        case 5:
            Auction_BuildBidderOrderWithSlotTies();
            if (Auction_FindBidderOrderTieStart(SEL) == 0) {
                r10 = 0;
                goto scan1_cond;
scan1_body:
                if (SEL == TBL(r10)) {
                    r4 = r10;
                    goto scan1_done;
                }
                r10++;
scan1_cond:
                if (r10 < Auction_GetBidderListCount()) goto scan1_body;
scan1_done:
                r10 = 0;
                goto scan2_cond;
scan2_body:
                if (SEL != TBL(r10)) goto scan2_done;
                r10++;
scan2_cond:
                if (r10 < Auction_GetBidderListCount()) goto scan2_body;
scan2_done:;
                r4 = ENT(r4) - ENT(r10);
                if (r4 < 6) {
                    r5 = 0;
                    goto pat1_cond;
pat1_body:
                    if (PAT(r5) == TBL(r10)) goto pat1_done;
                    r5++;
pat1_cond:
                    if (r5 < 6) goto pat1_body;
pat1_done:;
                    r6 = 4;
                    if (r4 == 5) {
                        if (Auction_GetBidderSlotValue(r5, 3)) r6 = 0;
                    }
                    if (r4 == 4) {
                        if (Auction_GetBidderSlotValue(r5, 3)) r6 = 1;
                    }
                    if (r4 == 3) {
                        if (Auction_GetBidderSlotValue(r5, 3)) r6 = 2;
                        else if (Auction_GetBidderSlotValue(r5, 2)) r6 = 0;
                    }
                    if (r4 == 2) {
                        if (Auction_GetBidderSlotValue(r5, 3)) r6 = 3;
                        else if (Auction_GetBidderSlotValue(r5, 2)) r6 = 1;
                        else if (Auction_GetBidderSlotValue(r5, 1)) r6 = 0;
                    }
                    if (r4 == 1) {
                        if (Auction_GetBidderSlotValue(r5, 3)) r6 = 3;
                        else if (Auction_GetBidderSlotValue(r5, 2)) r6 = 2;
                        else if (Auction_GetBidderSlotValue(r5, 1)) r6 = 1;
                        else if (Auction_GetBidderSlotValue(r5, 0)) r6 = 0;
                    }
                    if (r4 == 0) {
                        if (Auction_GetBidderSlotValue(r5, 3)) r6 = 3;
                        else if (Auction_GetBidderSlotValue(r5, 2)) r6 = 3;
                        else if (Auction_GetBidderSlotValue(r5, 1)) r6 = 2;
                        else if (Auction_GetBidderSlotValue(r5, 0)) r6 = 1;
                    }
                    if (r6 != 4) {
                        r5 = Auction_FindCurrentBidderIndex();
                        if (a1 >= 50) {
                            a1 = a1 - 50;
                            r4 = Auction_SelectActiveBidderSlotDescending(r5, r6, a1);
                            if (r4 == 4) {
                                r4 = Auction_SelectActiveBidderSlotAscending(r5, r6, a1);
                                if (r4 == 4) r4 = Auction_FindNextActiveBidderSlot(r5, r6);
                            }
                        } else {
                            a1 = 50 - a1;
                            r4 = Auction_SelectActiveBidderSlotAscending(r5, r6, a1);
                            if (r4 == 4) {
                                r4 = Auction_SelectActiveBidderSlotDescending(r5, r6, a1);
                                if (r4 == 4) r4 = Auction_FindPreviousActiveBidderSlot(r5, r6);
                            }
                        }
                        SLOT(r5) = r4;
                    }
                }
            }
            break;
        case 6:
            r4 = Auction_FindCurrentBidderIndex();
            {
                u8 *slotValue;
                r3 = (s32)(Q + r4 * 0x118);
                slotValue = *(u8 **)(r3 + a3 * 4 + 0x114);
                *slotValue = *slotValue + (s8)a1;
            }
            break;
        case 7:
            Auction_BuildBidderOrderWithSlotTies();
            r0 = Auction_FindBidderOrderIndex(SEL);
            if (r0 != 0) {
                r2 = *(s8 *)(Q + 0x96d);
                r6 = ENT(0);
                r4 = r6 - ENT(r0);
                r0 = *(s32 *)(Q + 0xcc);
                r5 = r0 - r2;
                if (r4 < r5 * 3) {
                    r7 = 0;
                    goto pat2_cond;
pat2_body:
                    if (TBL(0) == PAT(r7)) goto pat2_done;
                    r7++;
pat2_cond:
                    if (r7 < 6) goto pat2_body;
pat2_done:;
                    bidderIndex = Auction_FindCurrentBidderIndex();
                    r6 = r4;
                    r7 = Auction_GetBidderSlotValue(bidderIndex, 3);
                    r8 = Auction_GetBidderSlotValue(bidderIndex, 2);
                    r9 = Auction_GetBidderSlotValue(bidderIndex, 1);
                    r0 = Auction_GetBidderSlotValue(bidderIndex, 0);
                    r10 = 0;
                    goto consume_cond;
consume_body:
                    if (r7 != 0) { r7--; r6 -= 5; }
                    else if (r8 != 0) { r8--; r6 -= 3; }
                    else if (r9 != 0) { r9--; r6 -= 2; }
                    else if (r0 != 0) { r0--; r6 -= 1; }
                    r10++;
consume_cond:
                    if (r10 < r5) goto consume_body;
                    if (r6 <= 0) {
                        r5 = 4;
                        if (r4 >= 3) {
                            r5 = 3;
                        } else {
                            if (r4 == 2) r5 = 2;
                            if (r4 == 1) r5 = 1;
                            if (r4 == 0) r5 = 0;
                        }
                        if (r5 != 4) {
                            if (a1 >= 50) {
                                a1 = a1 - 50;
                                r4 = Auction_SelectActiveBidderSlotDescending(bidderIndex, r5, a1);
                                if (r4 == 4) r4 = Auction_SelectActiveBidderSlotAscending(bidderIndex, r5, a1);
                            } else {
                                a1 = 50 - a1;
                                r4 = Auction_SelectActiveBidderSlotAscending(bidderIndex, r5, a1);
                                if (r4 == 4) r4 = Auction_SelectActiveBidderSlotDescending(bidderIndex, r5, a1);
                            }
                            SLOT(bidderIndex) = r4;
                        }
                    }
                }
            }
            break;
        default:
            break;
        }
        return 2;
    }
    case 0x12:
    {
        ScriptVm_ReadArguments(vm, gAuctionCommand12ArgumentFormatStorage, &e2, &op2, &b1, &b2);
        if (e2 != 0) goto fail;
        switch (op2) {
        case 0:
            vm->intResult = gAuctionSelectedAreaId;
            break;
        case 1:
            vm->intResult = *(s8 *)(Q + 0x96e);
            break;
        case 2:
            vm->intResult = *(s32 *)(Q + 0xcc) - *(s8 *)(Q + 0x96d);
            break;
        case 3:
            vm->intResult = Auction_CountRemainingProgressThresholds();
            break;
        case 4:
            vm->intResult = Auction_CountRecordProgressThresholds(b1);
            break;
        case 5:
            r2 = 0;
            r4 = 0;
            goto count_cond;
count_body:
            if (*(s8 *)(Q + r4 + 0xd8c) != 0) r2++;
            r4++;
count_cond:
            if (r4 < 5) goto count_body;
            vm->intResult = r2 + 1;
            break;
        case 6:
            r4 = Auction_FindCurrentBidderIndex();
            vm->intResult = **(u8 **)(Q + r4 * 0x118 + b1 * 4 + 0x114);
            break;
        case 7:
            Auction_BuildBidderOrderWithRandomTies();
            vm->intResult = Auction_FindBidderOrderTieStart(SEL);
            break;
        case 8:
            Auction_BuildBidderOrderWithRandomTies();
            vm->intResult = *(s32 *)(Q + 0x928);
            break;
        case 9:
            Auction_BuildBidderOrderWithRandomTies();
            r4 = Auction_FindBidderOrderIndex(SEL) + 1;
            if (r4 >= Auction_GetBidderListCount()) {
                vm->intResult = 0;
            } else {
                vm->intResult = ENT(r4);
            }
            break;
        case 10:
            Auction_BuildBidderOrderWithRandomTies();
            r0 = Auction_FindBidderOrderIndex(SEL);
            vm->intResult = ENT(r0);
            break;
        case 11:
            Auction_BuildBidderOrderWithRandomTies();
            r0 = Auction_FindBidderOrderIndex(0x20);
            vm->intResult = ENT(r0);
            break;
        case 12:
            r5 = 0;
            r4 = 0xa9;
            goto range_cond;
range_body:
            if (SEL == SaveData_GetByteVariable((u16)r4)) r5++;
            r4++;
range_cond:
            if (r4 <= 0xbd) goto range_body;
            vm->intResult = r5;
            break;
        case 13:
            r0 = Auction_GetAssignedBidder(gAuctionSelectedAreaId);
            if (SEL == r0) vm->intResult = 1;
            else vm->intResult = 0;
            break;
        case 14:
            if (*(s8 *)(Q + 0xd91) == gAuctionSelectedAreaId) vm->intResult = 1;
            else vm->intResult = 0;
            break;
        case 15:
            r4 = 0;
            goto last_cond;
last_body:
            if (*(s8 *)(Q + r4 + 0xd91) == 0) goto last_done;
            r4++;
last_cond:
            if (r4 < 5) goto last_body;
last_done:;
            r4--;
            if (r4 < 0) r4 = 0;
            if (gAuctionSelectedAreaId == *(s8 *)(Q + r4 + 0xd91)) vm->intResult = 1;
            else vm->intResult = 0;
            break;
        case 16: {
            s32 ch;
            r3 = 0;
            r4 = 0;
            r1 = b1;
            goto find_cond;
find_body:
            ch = ((s8 *)r2)[r4];
            if (ch == 0) goto find_done;
            if (r1 == ch) { r3 = 1; goto find_done; }
            r4++;
find_cond:
            r2 = (s32)(Q + 0xd91);
            if (r4 < 5) goto find_body;
find_done:;
            vm->intResult = r3;
            break;
        }
        case 17:
            r5 = 1;
            r4 = 0;
            goto all_cond;
all_body:
            if (*(s8 *)(Q + r4 + 0xd91) == 0) { r5 = 0; goto all_done; }
            if (b1 == *(s8 *)(Q + r4 + 0xd8c)) goto all_done;
            r4++;
all_cond:
            if (r4 < 5) goto all_body;
all_done:;
            vm->intResult = r5;
            break;
        case 18:
            vm->intResult = gAuctionFirstBidderId[b1];
            break;
        case 19:
            vm->intResult = *(s8 *)(Q + 0x96f);
            break;
        case 20:
            vm->intResult = Auction_GetBidderListCount();
            break;
        case 21:
            vm->intResult = *(s8 *)(Q + 0x971);
            break;
        case 22:
            e2 = SaveData_GetByteVariable(0x16);
            r0 = Auction_GetAssignmentGroupIndex(e2);
            if (Auction_GetAssignmentGroupFlagMaskOne(r0) != 0) vm->intResult = 0;
            else vm->intResult = 1;
            break;
        default:
            vm->intResult = 0;
            break;
        }
        return 2;
    }
    default:
        break;
    }
fail:
    return ScriptBuiltin_DispatchGameDataOperations(vm, id);
}

// linker-alias: gAuctionCommand12ArgumentFormatStorage gAuctionCommand11ArgumentFormatStorage 0xc .data
char gAuctionCommand11ArgumentFormatStorage[24] =
    "%d%d%d%d%d\0\0"
    "%d%d%d%d";
