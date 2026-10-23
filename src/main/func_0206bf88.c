#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void func_02009594(void *, u32, u32);
extern u32 func_ov007_0213575c(void *, u32);
s32 func_0206bf88(S *s)
{
    u32 b[6];
    s32 i;
    func_02009594(b, 0, 0x18);
    func_ov007_0213575c(b, 6);
    s->f208 = 0;
    i = 0;
    goto cond;
body:
    if (b[i++] != 0) s->f208 = s->f208 + 1;
cond:
    if (i < 6) goto body;
    return 2;
}
