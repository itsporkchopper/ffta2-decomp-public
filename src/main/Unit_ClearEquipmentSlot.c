#include "types.h"
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 func_020efb70(void *o, u32 i);
extern u32 Unit_GetProperty(void *o, u32 i);
extern void Inventory_DecrementEquippedCount(u32 id);
extern void func_020b8920(void *o, u32 v);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
static inline s32 chk(u8 *o, u32 m) { return (Unit_GetProperty(o, 8) & m) != 0; }

u32 Unit_ClearEquipmentSlot(u8 *o, u32 idx, s32 flag)
{
    u16 buf[5];
    u32 id, r;
    s32 a, b;
    if (o == 0) return 0;
    if (idx >= 5) return 0;
    id = *(u16 *)(o + idx * 2 + 0x44);
    if (id < 1 || id > 0x19b) return 0;
    MI_CpuCopy8(o + 0x44, buf, 10);
    r = func_020efb70(o, idx);
    a = 0;
    b = 0;
    if (!chk(o, 1)) {
        if (!chk(o, 4)) b = 1;
    }
    if (b) {
        if (!chk(o, 0x20)) a = 1;
    }
    if (a && flag) Inventory_DecrementEquippedCount(id);
    *(u16 *)(o + idx * 2 + 0x44) = 0;
    if (r & 1) *(u16 *)(o + 0x4e) = 0;
    if (r & 2) func_020b8920(o, 0);
    r = 0;
    flag = 0;
    goto cond;
body:
    if (buf[flag] != *(u16 *)(o + flag * 2 + 0x44)) r |= 1 << flag;
    flag++;
cond:
    if (flag < 5) goto body;
    return r;
}
