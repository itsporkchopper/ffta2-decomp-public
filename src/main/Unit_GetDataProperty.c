#include "types.h"

extern BOOL Unit_HasResettableType(void *r);
extern s32 UnitData_GetProperty(u32 a, u32 b, s32 c);

s32 Unit_GetDataProperty(u8 *r, s32 id)
{
    u32 v;

    if (r == 0) {
        return 0;
    }
    v = r[5];
    if (Unit_HasResettableType(r) != 0) {
        switch (id) {
        case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58:
        case 0xb3: case 0xb4:
            v = 0;
            break;
        }
    }
    return UnitData_GetProperty(v, r[6], id);
}
