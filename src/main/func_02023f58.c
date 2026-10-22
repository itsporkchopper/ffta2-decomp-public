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
extern u32 func_02023ec8(u32);
extern void func_020237f0(u32);

void func_02023f58(u32 a, u32 b)
{
    data_02127f14.d = a;
    if (a != 0) {
        if (b != 0) {
            func_02023ec8(10);
        } else {
            func_020237f0(data_02127f14.b);
        }
    } else {
        func_02023ec8(data_02127f14.c);
    }
}
