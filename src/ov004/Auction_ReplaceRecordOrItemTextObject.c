#include "types.h"
extern u8 *gAuction;
extern void Obj_DestroyById(void *p);
extern void SaveData_GetByteVariable(u32 a);
extern u8 *Auction_GetAssignmentGroupIndex(void);
extern u8 *Auction_GetSavedState(void);
extern BOOL Auction_GetAssignmentGroupFlagMaskOne(u8 *p);
extern u32 Auction_CreateTextObject(u32 a, u32 b, u32 c);
void Auction_ReplaceRecordOrItemTextObject(s32 x) {
    u8 *r5;
    u8 *r4;
    u32 a;
    u32 b;
    if (x == 0) return;
    if (*(s32 *)(gAuction + 0xb0) != -1) {
        Obj_DestroyById(gAuction + 0xb0);
    }
    SaveData_GetByteVariable(0x16);
    r5 = Auction_GetAssignmentGroupIndex();
    r4 = Auction_GetSavedState();
    if (Auction_GetAssignmentGroupFlagMaskOne(r5) == 0) {
        a = x + 0xfa0;
        b = 1;
    } else {
        a = *(u16 *)(r4 + x * 2 + 0x2c) + 0x2f8 + 0x2800;
        b = 3;
    }
    *(u32 *)(gAuction + 0xb0) = Auction_CreateTextObject(a, b, 3);
}
