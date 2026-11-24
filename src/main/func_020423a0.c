#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];

extern void func_02042588(S *);
extern void func_0201b4d0(void *);
extern void func_02042350(S *);
extern s32 SND_RecvCommandReply(u32);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);
extern void func_0201ffe8(u32);
extern void func_0201f188(u32);

#pragma opt_strength_reduction off
void func_020423a0(S *s)
{
    u32 r;
    s32 j;
    func_02042588(s);
    func_0201b4d0(s->h94);
    func_02042350(s);
    r = 0;
    while (SND_RecvCommandReply(r) != 0) {
    }
    r = SND_GetCurrentCommandTag();
    SND_FlushCommand(2);
    SND_WaitForCommandProc(r);
    if (s->aa0 != 0) {
        func_0201ffe8(s->aa0);
        s->aa0 = 0;
    }
    j = 0;
    goto cond;
body:
    (s + j)->f4 = 0;
    j++;
cond:
    if (j < s->n) goto body;
    if (s->f5 == 0) {
        return;
    }
    func_0201f188(s->a98);
    s->a98 = 0;
    s->f5 = 0;
}
