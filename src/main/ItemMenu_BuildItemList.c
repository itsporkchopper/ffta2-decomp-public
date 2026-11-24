#include "types.h"
#pragma opt_lifetimes off
typedef struct { u32 f0; u32 f4; } G8;
extern struct { u32 f0; u32 f4_unused; G8 *f8; u32 fc; u8 f10; } data_02132410;
typedef struct { u16 h0; u8 b2; s8 b3; } R;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 ItemMenu_IsItemListed(u16 a, s32 b);
extern u32 *func_020a0c74(void);
extern void func_020efae0(u32 a, void *b, u32 c, void *d);
extern u32 func_020f1a04(void);
extern R *func_020f1a50(u32 i);
extern s32 func_0210a3d0(u16 id);
extern void func_0208a780(void *a, void *b, s32 c, s32 d, void *e);
extern s32 func_021084e8(u16 *a, u16 *b);

s32 ItemMenu_BuildItemList(u16 *out, u32 type)
{
    u32 mode;
    u32 i;
    u8 n = 0;
    u8 buf[0x64];
    u32 res;
    struct { u16 h; u8 b6; u8 b7; } q;

    MI_CpuFill8(out, 0, 0x200);
    if (data_02132410.f8 == 0 || (mode = data_02132410.f8->f4) == 2) {
        u32 *r = func_020a0c74();
        i = 0;
        if (((r[0] << 29) >> 31) == 0) {
            goto c1;
            b1:
            if (ItemMenu_IsItemListed(i, type) != 0) {
                { out[n] = i; n = (u8)(n + 1); }
            }
            i++;
            c1:
            if ((s32)i < 0x1af) goto b1;
        } else {
            goto c2;
            b2:
            if (ItemMenu_IsItemListed(i, type) != 0) {
                q.h = i;
                q.b6 = 0;
                q.b7 = 1;
                func_020efae0(data_02132410.fc, &q, data_02132410.f10, &res);
                if (res != 0) {
                    { out[n] = i; n = (u8)(n + 1); }
                }
            }
            i++;
            c2:
            if ((s32)i < 0x1af) goto b2;
        }
    } else if (mode == 0) {
        i = n;
        goto c3;
        b3:
        if (ItemMenu_IsItemListed(i, type) != 0) {
            { out[n] = i; n = (u8)(n + 1); }
        }
        i++;
        c3:
        if ((s32)i < 0x1af) goto b3;
    } else if (mode == 1) {
        u32 cnt = func_020f1a04();
        i = n;
        goto c4;
        b4:
        {
            R *p = func_020f1a50(i);
            if (p->b3 > 0 && type == func_0210a3d0(p->h0)) {
                { out[n] = p->h0; n = (u8)(n + 1); }
            }
            i++;
        }
        c4:
        if (i < cnt) goto b4;
    }
    if (type < 7 && (data_02132410.f8 == 0 || data_02132410.f8->f4 != 1)) {
        func_0208a780(buf, out, 2, n, func_021084e8);
    }
    return n;
}
