#include "types.h"
extern s32 func_0200a4e8(void);
extern s32 func_0200a4a0(void);
extern s32 func_0200a3d8(void);
extern u32 SND_RecvCommandReply(u32);
extern void SND_FlushCommand(u32);
extern void func_0200a478(void);
u32 func_02009ffc(u32 n) {
    if (func_0200a4e8() == 0) return 0;
    {
        u32 r = func_0200a4a0();
        if (r != 0) return r;
    }
    if ((n & 1) == 0) return 0;
    if (func_0200a3d8() > 0) {
        while (SND_RecvCommandReply(0) != 0) {}
        {
            u32 r = func_0200a4a0();
            if (r != 0) return r;
        }
        goto L;
    }
    SND_FlushCommand(1);
L:
    func_0200a478();
    do {
        SND_RecvCommandReply(1);
    } while (func_0200a4a0() == 0);
}
