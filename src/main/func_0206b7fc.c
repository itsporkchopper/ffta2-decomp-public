#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *func_020672ec(void);
extern void func_01ff9218(void *, const char *, ...);
extern void func_0201f188(void *);
extern void *func_02042724(s32);
extern void func_02009594(void *, s32, s32);
s32 func_0206b7fc(void)
{
    if (func_020672ec()->f940 != 0) func_0201f188(func_020672ec()->f940);
    func_020672ec()->f940 = func_02042724(0x38);
    func_02009594(func_020672ec()->f940, 0, 0x38);
    return 2;
}
