#include "types.h"
extern u32 Unit_GetProperty(void *o, u32 i);
extern u32 Unit_ClearEquipmentSlot(void *o, u32 idx, s32 flag);
extern s32 func_020f002c(u32 id);
extern s32 func_020f180c(u32 id);
typedef struct { u8 pad[0x24]; u8 f : 1; } Fl;
extern Fl *ItemData_GetRecord(u32 x);
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 func_020f1850(u8 *o, u32 idx, u32 x, s32 flag)
{
    u32 r = 0;
    s32 i;
    u32 v;
    if (o == 0) return r;
    v = (u16)Unit_GetProperty(o, 0x29);
    Unit_ClearEquipmentSlot(o, idx, flag);
    r |= 1 << idx;
    if (v == 0x35c) {
        if (v != (u16)Unit_GetProperty(o, 0x29)) {
            if (func_020f002c(x) != 0) {
                i = 0;
                goto c1;
            b1:
                if (i != idx) {
                    if (func_020f002c(*(u16 *)(o + i * 2 + 0x44)) != 0) {
                        Unit_ClearEquipmentSlot(o, i & 0xff, flag);
                        r |= 1 << i;
                    }
                }
                i++;
            c1:
                if (i < 5) goto b1;
            }
        }
    }
    if (v == 0x35a) {
        if (v != (u16)Unit_GetProperty(o, 0x29)) {
            if (func_020f002c(x) != 0) {
                if (ItemData_GetRecord(x)->f != 0) {
                    i = 0;
                    goto c2;
                b2:
                    if (i != idx) {
                        if (func_020f180c(*(u16 *)(o + i * 2 + 0x44)) != 0) {
                            Unit_ClearEquipmentSlot(o, i & 0xff, flag);
                            r |= 1 << i;
                        }
                    }
                    i++;
                c2:
                    if (i < 5) goto b2;
                }
            }
        }
    }
    return r;
}
