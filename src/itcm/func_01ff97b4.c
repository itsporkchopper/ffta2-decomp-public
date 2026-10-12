#include "types.h"
typedef struct {
    u8 pad[0x1010];
    u32 arr[0x80];
    u16 count;
} G;
extern G *data_0212e4a4;
extern void func_02030454(u32 a);
void func_01ff97b4(void)
{
    s32 i;
    G *p;
    if (data_0212e4a4 == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    func_02030454(p->arr[i]);
    i++;
cond:
    p = data_0212e4a4;
    if (i < p->count) goto body;
    p->count = 0;
}
