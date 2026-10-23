#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0xc000 + 0x90c - 0x3dd4]; Vt *vt; u8 pad3[0x30]; u32 *f940; } G;
extern G *func_020672ec(void);
extern u32 func_ov007_0213575c(void *, u32);
extern void func_0206b928(void);
s32 func_0206bfec(void)
{
    u32 b[6];
    s32 i;
    s32 d = 0;
    func_ov007_0213575c(b, 6);
    i = 0;
    goto cond;
body:
    if (b[i] != func_020672ec()->f940[i]) { d = 1; goto out; }
    i++;
cond:
    if (i < 6) goto body;
out:
    if (d != 0) {
        goto wc;
wb:
        func_020672ec()->vt->f(1);
wc:
        if (func_020672ec()->f3dd0 != 0) goto wb;
        func_ov007_0213575c(func_020672ec()->f940 + 6, 6);
        func_0206b928();
    }
    return 2;
}
