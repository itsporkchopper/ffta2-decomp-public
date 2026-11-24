#include "types.h"
#pragma opt_propagation off
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } E;
extern E gMsgGroups[];
extern struct { u8 pad[0x28]; u32 f28; } data_0212e4b0;
extern u8 gMsgPakPathFmt[];
extern s32 func_02084844();
extern s32 func_02084a98();
extern u32 func_0201d63c(void);
extern void OS_SPrintf();
extern u32 func_0201fce4();
extern u32 func_0201fea0(void);
extern u32 Mem_AllocFromHeap();
extern void func_0201ff60();
s32 Msg_LoadGroup(u32 a, s32 b, u32 c)
{
    u8 buf[0x20];
    s32 i;
    E *e;
    i = func_02084844((u16)(b * 1000));
    if (func_02084a98(b) != 0) return 0;
    e = &gMsgGroups[i];
    OS_SPrintf(buf, gMsgPakPathFmt, func_0201d63c());
    e->f8 = func_0201fce4(data_0212e4b0.f28, buf, b, 1);
    e->fc = func_0201fea0();
    e->f10 = Mem_AllocFromHeap(a, e->fc, 1, c);
    e->f0 = a;
    func_0201ff60(e->f8, e->f10, e->fc);
    return 1;
}
