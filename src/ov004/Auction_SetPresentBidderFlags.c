#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern void SaveData_GetByteVariable(int);
extern void func_020e89b4(void);
extern void func_020e89a0(void);
extern int func_020e8b6c(void);
extern void SaveData_SetFlag(int, int);
extern int SaveData_GetFlag(int);

#define K(i) (*(s8 *)(gAuction.p + (i) * 0x118 + 0x127))

#pragma opt_strength_reduction off
void Auction_SetPresentBidderFlags(void)
{
    int i;
    SaveData_GetByteVariable(0x16);
    func_020e89b4();
    func_020e89a0();
    i = 1;
    goto cond;
body:
    if (K(i) == 0xf) SaveData_SetFlag(0x6e0, 1);
    if (K(i) == 0x16) {
        SaveData_SetFlag(0x6e1, 1);
        SaveData_SetFlag(0x6e1 + 0xba, 1);
    }
    if (K(i) == 0xb) SaveData_SetFlag(0x6e1 - 0x14, 1);
    if (K(i) == 0x1f) SaveData_SetFlag(0x6e1 - 0x13, 1);
    if (!SaveData_GetFlag(0x4ca) && K(i) == 0x1d) SaveData_SetFlag(0x6e1 - 0x15, 1);
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
