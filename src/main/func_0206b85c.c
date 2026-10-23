#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *func_020672ec(void);
extern void func_01ff9218(void *, const char *, ...);
extern void func_0201f188(void *);
s32 func_0206b85c(void)
{
    if (func_020672ec()->f940 != 0) {
        func_0201f188(func_020672ec()->f940);
        func_020672ec()->f940 = 0;
    }
    return 2;
}
