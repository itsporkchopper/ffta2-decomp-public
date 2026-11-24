#pragma opt_lifetimes off
#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
typedef struct { u32 pad[2]; u32 f8, fc; } N;
extern E data_0212f12c[];
extern E data_0212f0dc[];
extern u8 data_0212f054[];
extern N *data_0212f048[2];
extern void DList_FreeAllToPool(void *, void *);
extern void Mem_FreeThunk(void *);
extern void func_020a0e28(void);
extern void MI_CpuFill8(void *, u32, u32);
void func_020a152c(void) {
    u8 i = 0;
    goto c1;
b1:
    DList_FreeAllToPool(&data_0212f12c[i].c, data_0212f054);
    DList_FreeAllToPool(&data_0212f12c[i].d, data_0212f054);
    MI_CpuFill8(&data_0212f12c[i], 0, 0x14);
    i++;
c1:
    if (i < 0xf) goto b1;
    i = 0;
    goto c2;
b2:
    DList_FreeAllToPool(&data_0212f0dc[i].c, data_0212f054);
    DList_FreeAllToPool(&data_0212f0dc[i].d, data_0212f054);
    i++;
c2:
    if (i < 4) goto b2;
    if (data_0212f048[0] != 0) {
        DList_FreeAllToPool(&data_0212f048[0]->f8, data_0212f054);
        DList_FreeAllToPool(&data_0212f048[0]->fc, data_0212f054);
        Mem_FreeThunk(data_0212f048[0]);
        data_0212f048[0] = 0;
    }
    if (data_0212f048[1] != 0) {
        DList_FreeAllToPool(&data_0212f048[1]->f8, data_0212f054);
        DList_FreeAllToPool(&data_0212f048[1]->fc, data_0212f054);
        Mem_FreeThunk(data_0212f048[1]);
        data_0212f048[1] = 0;
    }
    func_020a0e28();
}
