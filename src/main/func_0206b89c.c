#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
extern G *func_020672ec(void);
extern s32 func_020ad488(void);
s32 func_0206b89c(void)
{
    for (;;) {
        if (func_020ad488() != 0) break;
        func_020672ec()->vt->f(1);
    }
    return 2;
}
