#include "types.h"

extern u8 *func_020cb288(u32 id);
extern void func_02009594(void *p, u32 v, u32 n);
extern u8 func_ov007_0213e298(u32 id);

void func_ov007_021349d8(u8 *out, u32 id)
{
    u8 *p = func_020cb288(id);
    if (id == 0) {
        return;
    }
    func_02009594(out, 0, 0x20);
    *(u16 *)out = id;
    out[2] = func_ov007_0213e298(id);
    out[3] = p[0x29];
}
