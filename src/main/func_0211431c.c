#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; } E;
extern E gResourceHeaps[];
extern E data_02132f40[];
extern char data_02132eb4[];
extern struct { u32 f0; u32 f4; } data_02132ea0;
extern void DList_FreeAllToPool(void *a, void *b);
extern void func_02114074(void);
extern void Mem_FreeThunk(u32 a);
extern void func_02114698(void);
void func_0211431c(void)
{
    u8 i = 0;
    goto cond;
body:
    if (i != 4) {
        E *e = &gResourceHeaps[i];
        DList_FreeAllToPool(&e->f8, data_02132eb4);
        DList_FreeAllToPool(&e->fc, data_02132eb4);
        gResourceHeaps[i].f0 = 0;
        data_02132f40[i].f0 = 0;
    }
    i++;
cond:
    if (i < 5) goto body;
    func_02114074();
    if (data_02132ea0.f0 != 0) {
        Mem_FreeThunk(data_02132ea0.f0);
        data_02132ea0.f0 = 0;
    }
    func_02114698();
}
