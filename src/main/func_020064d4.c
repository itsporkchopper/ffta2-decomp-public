#include "types.h"

typedef struct { u32 v; u32 p1; u32 p2; } W;
extern W data_0211e93c[];
extern W data_0211e940[];
extern W data_0211e944[];
extern u16 data_0211b988[];
extern u8 data_027e0000[];
extern void func_02006768(u32);
void func_020064d4(u32 i)
{
    void (*fn)(u32);
    u32 m;
    u32 sh;
    sh = data_0211b988[i];
    m = 1 << sh;
    fn = (void (*)(u32))data_0211e93c[i].v;
    data_0211e93c[i].v = 0;
    if (fn != 0) {
        fn(data_0211e944[i].v);
    }
    ((u32 *)data_027e0000)[0xffe] |= m;
    if (data_0211e940[i].v == 0) {
        func_02006768(m);
    }
}
