#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u16 h0;
    u8 p2[4];
    u8 b6;
    u8 p7[0x1d];
    u8 b24_0 : 1;
    u8 b24_1 : 1;
    u8 b24_2 : 1;
    u8 b24_3 : 1;
    u8 b24_4 : 4;
    u8 b25_0 : 5;
    u8 b25_5 : 1;
    u8 b25_6 : 2;
} R;
extern void MI_CpuFill8(void *, u32, u32);
extern void Unit_BuildEquipmentClassPermissionBits(u32, u32, void *);
extern R *ItemData_GetRecord(u32);
extern u32 BitArray_Test(void *, u32);
u32 Unit_CheckEquipmentForTemplateAndType(u32 a, u32 b, u32 c, u32 d, u16 *e, u32 m, s8 sidx)
{
    u32 v;
    u32 f = 1;
    s32 i;
    u16 list[5];
    u32 out[2];
    u8 cnt[7];
    MI_CpuFill8(cnt, 0, 7);
    i = 0;
    if (sidx >= 0) {
        goto c1;
b1:
        list[i] = e[i];
        if (m & (1 << i)) list[i] |= 0x8000;
        i++;
c1:
        if (i < 5) goto b1;
        m = 0;
        i = m;
        {
            s32 j = m;
top:
            if (j == 5) goto out1;
            if (j == sidx) {
                v = list[j];
                j++;
                goto top;
            }
            list[i] = list[j];
            i++;
            j++;
            goto top;
        }
out1:
        list[4] = v;
        i = 0;
        goto c3;
b3:
        if (list[i] & 0x8000) {
            m |= 1 << i;
            list[i] &= ~0x8000;
        }
        i++;
c3:
        if (i < 5) goto b3;
    } else {
        goto c2;
b2:
        list[i] = e[i];
        i++;
c2:
        if (i < 5) goto b2;
    }
    Unit_BuildEquipmentClassPermissionBits(a, b, out);
    i = 0;
    goto c4;
b4:
    v = list[i];
    if (v == 0) goto n4;
    if (m & (1 << i)) f |= 2; else f &= ~2;
    if (v < 1 || v > 0x19b) goto n4;
    {
        R *r;
        u32 x;
        v = (u32)ItemData_GetRecord(v);
        r = (R *)v;
        x = BitArray_Test(out, r->h0);
        if (r->b25_5) x = c;
        if (x == 0) {
            switch (r->h0) {
            case 0x1a:
                if (d == 0x363) x = 1;
                break;
            case 0x1c:
                if (d == 0x373) x = 1;
                break;
            case 0x1b:
            case 0x1e:
                if (d == 0x374) x = 1;
                break;
            }
        }
        if (x == 0) return f | 4;
        switch (r->b6) {
        case 1: {
            s32 k;
            s32 y = cnt[1];
            u32 s;
            s32 q = y & 0x1f;
            if (q > 2) return f | 0x100;
            s = r->b24_0;
            k = 1;
            if (s) k = 2;
            if (d != 0x35c && r->h0 != 0x1a) {
                if (y & 0x40) return f | 0x1000;
            }
            if (d == 0x35a) {
                if (!r->b24_3) {
                    if (s) return f | 0x2000;
                }
                k = 1;
            }
            if (d == 0x35b) {
                if (!r->b24_2 && s == 0) return f | 0x4000;
                k = 2;
            }
            if (d == 0x35c) {
                if (q >= 1 && r->h0 != 0x1a && (y & 0x40)) {
                    if (!(y & 0x20) || !r->b24_1) return f | 0x8000;
                }
                if (r->b24_1) cnt[1] |= 0x20;
            }
            if (r->h0 == 0x1a) cnt[1] |= 0x80;
            else cnt[1] |= 0x40;
            cnt[1] += k;
            q = cnt[1] & 0x1f;
            if (q > 2) {
                if (q - k <= 1) f |= 0x200;
                return f | 0x100;
            }
            break;
        }
        case 2:
        case 3:
        case 4:
        case 5:
            if (cnt[r->b6] != 0) return f | 0x100;
            cnt[r->b6]++;
            break;
        case 6:
            cnt[6]++;
            break;
        default:
            break;
        }
    }
n4:
    i++;
c4:
    if (i < 5) goto b4;
    return 0;
}
