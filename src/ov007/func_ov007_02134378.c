#include "types.h"

typedef struct E {
    u16 id;
    u8 pad2[2];
    u8 n;
    u8 f5;
    u8 pad6[2];
    u32 ptr[6];
} E;

extern void func_02009594(void *p, u32 v, u32 n);
extern E *func_ov007_02133f48(u8 *a);

u8 func_ov007_02134378(u8 *a, s32 idx, u32 *dst, s32 cnt)
{
    E *e;
    s32 i;
    if (a == 0) {
        return 0;
    }
    if (idx >= a[0x82]) {
        return 0;
    }
    func_02009594(dst, 0, cnt * 4);
    if (idx == -1) {
        e = (E *)(a + 0xac);
    } else {
        e = func_ov007_02133f48(a);
        if (e == 0) {
            return 0;
        }
    }
    i = 0;
    goto cond;
body:
    if (i >= 6) {
        goto end;
    }
    dst[i] = e->ptr[i];
    i++;
cond:
    if (i < cnt) goto body;
end:
    return e->n;
}
