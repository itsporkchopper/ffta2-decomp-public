#include "types.h"

typedef struct { void (*fn)(u32); u32 flag; u32 arg; } Ent;
extern Ent data_0211e93c[];
extern u16 data_0211b988[];
extern u8 data_027e0000[];
extern void func_02006768(u32);

void func_020064d4(u32 i)
{
    void (*fn)(u32) = data_0211e93c[i].fn;
    u32 m;
    data_0211e93c[i].fn = 0;
    m = 1 << data_0211b988[i];
    if (fn != 0) {
        fn(data_0211e93c[i].arg);
    }
    ((u32 *)data_027e0000)[0xffe] |= m;
    if (data_0211e93c[i].flag == 0) {
        func_02006768(m);
    }
}
