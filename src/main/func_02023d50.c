#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32 d;
    u32 e;
} G;

extern G data_02127f14;
extern void func_020237f0(void);
extern void func_02114560(void);
extern void func_02090ed0(u32);
extern void Mem_FreeThunk(u32);

void func_02023d50(void)
{
    if (data_02127f14.a == 0 || data_02127f14.b == 0) {
        return;
    }
    func_020237f0();
    func_02114560();
    data_02127f14.b = 0;
    data_02127f14.c = 0;
    func_02090ed0(0);
    if (data_02127f14.e == 0) {
        return;
    }
    Mem_FreeThunk(data_02127f14.e);
    data_02127f14.e = 0;
}
