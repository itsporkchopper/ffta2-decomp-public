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
extern void func_020f560c(u32 id, u32 *p, u32 n);
extern void func_ov007_021341d4(u8 *a, s32 idx);

void func_ov007_021342a4(u8 *a, s32 idx, u32 *src, s32 cnt, s32 flag)
{
    E *e;
    u32 v;
    s32 i;
    if (a == 0) {
        return;
    }
    if (idx == -1) {
        e = (E *)(a + 0xac);
    } else {
        e = (E *)(a + 0xcc + idx * 0x7c);
    }
    if (e->id == 0) {
        return;
    }
    e->n = 0;
    func_02009594(e->ptr, 0, 0x18);
    i = 0;
    goto cond;
body:
    if (i >= 6) {
        goto end;
    }
    e->ptr[i] = src[i];
    if (src[i] != 0) {
        e->n++;
    }
    i++;
cond:
    if (i < cnt) goto body;
end:
    if (idx >= 0 && e->n != 0) {
        func_020f560c(e->id, e->ptr, 6);
    }
    if (flag == 0) {
        return;
    }
    if (idx < 0) {
        return;
    }
    func_ov007_021341d4(a, idx);
}
