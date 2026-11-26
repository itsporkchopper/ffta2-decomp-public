#include "types.h"

typedef struct {
    u32 f0, f4, f8, fc;
    s16 f10, f12;
    u8 pad14[4];
    u32 f18, f1c;
    u32 g0 : 1;
    u32 g1 : 1;
    u32 g2 : 1;
    u32 g3 : 1;
    u32 pad : 28;
    u16 f24;
    u16 pad26;
    u32 f28;
    s16 f2c, f2e;
    u32 h0 : 1;
    u32 padh : 31;
} S;

typedef struct {
    u8 pad0[0x86];
    u16 f86;
    u8 pad88[0xd1 - 0x88];
    u8 fd1;
    u16 fd2;
    u16 fd4;
    u8 padd6[0xf8 - 0xd6];
    u32 ff8;
} O;

extern u16 gMenuWidgetChoiceWindowMessageIds[];
extern u32 gMenuWidgetChoiceWindowCallbackFlags[];
extern u32 data_02131b88;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 func_020e6010(void *p);
extern void func_020e5354(void);
extern void Sound_PlayMenuEffect(u32);
extern u32 func_020f4f30(u32);

void MenuWidget_CreateCompositeChoiceWindow(O *o, u32 k)
{
    S s;
    MI_CpuFill8(&s, 0, 0x34);
    if (k >= 0x10) {
        return;
    }
    o->fd1 = k;
    s.f28 = (u32)o;
    s.f24 = gMenuWidgetChoiceWindowMessageIds[o->fd1];
    switch (k) {
    case 9:
    case 10:
        data_02131b88 = func_020f4f30(o->f86);
        break;
    }
    if (gMenuWidgetChoiceWindowCallbackFlags[o->fd1] != 0) {
        s.h0 = 1;
    } else {
        s.f2c = 3;
        s.f2e = 0;
    }
    MI_CpuFill8(&s, 0, 0x24);
    s.f0 = 1;
    s.fc = 0;
    s.f18 = 0;
    s.f1c = 1;
    s.f10 = 0x7fff;
    s.f12 = 0x7fff;
    s.f4 = 0;
    s.f8 = 1;
    s.f0 = 1;
    s.g3 = 1;
    s.g0 = 1;
    o->ff8 = func_020e6010(&s);
    func_020e5354();
    Sound_PlayMenuEffect(1);
    o->fd2 = 0;
}
