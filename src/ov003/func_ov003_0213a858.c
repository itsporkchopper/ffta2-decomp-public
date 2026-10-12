#include "types.h"

typedef struct G { u8 pad[0x88b0]; s32 w8b0; } G;
typedef struct R { u8 pad[0x2a]; u16 h2a; } R;
extern G *data_ov003_0213f0a0;
extern u8 data_021318e4[];
extern s32 data_021318a8;
extern R *func_020cb6c4(void);
extern s32 func_020d0bf8(u32 a);
extern s32 func_020e8b6c(void);

#pragma opt_strength_reduction off
void func_ov003_0213a858(u32 a)
{
    s32 i;
    u32 h = func_020cb6c4()->h2a;
    if (h != 0 && func_020d0bf8(h) != 0) return;
    i = 0;
    goto cond;
body:
    if (data_021318e4[i] == a) goto done;
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
done:
    if (i != func_020e8b6c()) return;
    if (i >= data_ov003_0213f0a0->w8b0) return;
    data_021318e4[data_021318a8] = a;
    data_021318a8 = data_021318a8 + 1;
}
