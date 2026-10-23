#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
extern G *func_020672ec(void);
extern void func_ov007_02135644(void);
extern void func_ov007_02135648(void);
extern s32 func_020ac120(void);
s32 func_0206b700(void)
{
    func_ov007_02135644();
    for (;;) {
        if (func_020ac120() != 0) break;
        func_020672ec()->vt->f(1);
    }
    func_ov007_02135648();
    return 2;
}
