#include "types.h"
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u16 h10;
    u16 h12;
    u32 pad14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u16 h24;
    u16 pad26;
    void *f28;
    u32 pad2c[2];
} W;
typedef struct {
    u8 pad0[0x84];
    u16 h84;
    u8 pad86[10];
    u8 b90;
    u8 b91;
    u8 b92;
    u8 b93;
    u16 h94;
    u16 h96;
    u16 h98;
    u16 h9a;
    u8 pad9c[0x84];
    u32 f120;
} O;
typedef struct { u8 pad[0x2b]; u8 b2b; } Q;
extern vu16 gTextSubstitutionToken17MessageId;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Sound_PlayMenuExtEffect(s32 a);
extern Q *SystemData_GetMenuEntryDefinition(u32 a);
extern u32 UiWindow_CreateMessageRequest(W *w);
extern void UiWindow_OpenRequest(void);
void UiWindow_OpenSegmentedSequenceMessage(O *o)
{
    W w;
    MI_CpuFill8(&w, 0, 0x34);
    w.f28 = o;
    MI_CpuFill8(&w, 0, 0x24);
    w.f0 = 1;
    w.f4 = 0;
    w.fc = 0;
    w.f18 = 0;
    w.f1c = 1;
    w.f20 |= 8;
    w.f8 = 1;
    w.f0 = 1;
    w.h10 = 0x7fff;
    w.h12 = 0x7fff;
    switch (o->b92) {
    case 4:
        w.h24 = 0xaff7;
        w.f20 = (w.f20 & ~1) | 1;
        Sound_PlayMenuExtEffect(6);
        break;
    case 5:
        w.h24 = 0xaff6;
        break;
    case 6:
        w.h24 = SystemData_GetMenuEntryDefinition(o->h84)->b2b + 0x7c + 0xc000;
        break;
    }
    gTextSubstitutionToken17MessageId = o->h84 + 0x1770;
    o->f120 = UiWindow_CreateMessageRequest(&w);
    UiWindow_OpenRequest();
    o->b90 = 1;
    o->b91 = 0;
    o->h94 = 0;
    o->h96 = 0;
    o->h98 = 0x14;
    o->h9a = 3;
}
