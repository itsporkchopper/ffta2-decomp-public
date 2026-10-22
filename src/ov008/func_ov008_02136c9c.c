#include "types.h"

typedef struct {
    u16 id;
    u8 pad[1];
    s8 n;
} E;

extern u32 func_020f1a04(void);
extern void func_02009594(void *p, u32 v, u32 n);
extern E *func_020f1a50(u32 i);
extern u32 func_ov008_02136c00(u32 v, s32 sel);

u32 func_ov008_02136c9c(u16 *out, s32 sel)
{
    u32 i;
    u8 n;
    u32 cnt;
    E *e;

    n = 0;
    cnt = func_020f1a04();
    func_02009594(out, n, 0x198);
    i = n;
    goto cond;
body:
    e = func_020f1a50(i);
    if (e->n > 0 && func_ov008_02136c00(e->id, sel) != 0) {
        out[n] = e->id;
        n++;
    }
    i++;
cond:
    if (i < cnt) goto body;
    return n;
}
