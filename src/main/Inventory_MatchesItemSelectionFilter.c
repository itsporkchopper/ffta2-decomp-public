#include "types.h"
typedef struct {
    u8 pad[0x24];
    u8 lo : 7;
    u8 a : 1;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
} F;
extern F *ItemData_GetRecord(void);
s32 Inventory_MatchesItemSelectionFilter(u32 x, u32 sel)
{
    F *p = ItemData_GetRecord();
    s32 r = 1;
    switch (sel - 0x81) {
    case 0: r = p->a; break;
    case 1: r = p->b0; break;
    case 2: r = p->b1; break;
    case 3: r = p->b2; break;
    case 4: r = p->b3 + p->a; break;
    case 5: r = p->b4; break;
    }
    return r != 0;
}
