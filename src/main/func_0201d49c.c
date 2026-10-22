#include "types.h"

typedef struct S {
    u8 pad0[0xe8];
    u8 sub[0x28];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 w114;
    s32 w118;
    u32 w11c;
    s32 w120;
    u8 pad124[0x28];
    s32 *p14c;
    u32 w150;
    s32 w154;
    s32 w158;
    s32 w15c;
    u8 pad160[8];
    void (*fn168)(struct S *);
    u32 w16c;
    void (*fn170)(struct S *);
} S;


extern u32 func_02008b2c(void);
extern void func_02008b40(u32 a);
extern u32 *func_0201a864(void *a, u32 *b);
extern void func_0201a804(void *a, u32 *b);
extern void func_0201d50c(u32 *a);

void func_0201d49c(void *a, u32 b)
{
    u32 r4 = func_02008b2c();
    u32 *r5;
    u32 *r6;
    for (r5 = func_0201a864(a, 0); r5 != 0; r5 = r6) {
        r6 = func_0201a864(a, r5);
        if (r5[2] == b) {
            func_0201a804(a, r5);
            func_0201d50c(r5);
        }
    }
    func_02008b40(r4);
}
