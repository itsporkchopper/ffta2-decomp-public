#include "types.h"

typedef struct {
    u8 pad[0xc];
    u32 w0c;
    u8 pad2[0x2c - 0x10];
    u32 w2c;
} Req;

extern u32 data_02128014[];
extern u8 data_0211bedc[];
extern u8 data_0211bf59[];
extern void func_02009594(void *, u32, u32);
extern void func_0202443c(Req *);
extern void func_020d6cac(u32);

void func_02024e08(void)
{
    Req q;

    if (data_02128014[2] == 0) {
        return;
    }
    func_02009594(&q, 0, 0x30);
    q.w0c = data_02128014[2];
    data_0211bedc[0x7d] = 0x1f;
    q.w2c = (u32)data_0211bf59;
    func_0202443c(&q);
    func_020d6cac(0);
}
