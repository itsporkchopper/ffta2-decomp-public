#include "types.h"

typedef struct {
    s32 f0; s32 f4; s32 f8; s32 fc; s16 h10; s16 h12; u8 pad14[4];
    s32 f18; s32 f1c;
    u32 a0 : 1; u32 a1 : 2; u32 a3 : 1; u32 arest : 28;
    u16 h24; u8 pad26[2];
    u16 pad28a; u16 h2a;
    u16 h2c; u16 pad2e;
    u32 b0 : 1; u32 brest : 31;
} L;
typedef struct { u8 pad[0xd0]; s32 fd0; } O;
extern void MI_CpuFill8(void *, s32, s32);
extern void Text_SetPrimaryArgument(s32);
extern s32 UiWindow_CreateMessageRequest(L *);
extern void UiWindow_OpenRequest(void);
extern void Sound_PlayMenuEffect(s32);
extern void UiWindow_SetChildChoiceRequestCurrentSuppressed(s32);

void UiWindow_OpenMessageIndexSelectionPrompt(O *o, s32 a, s32 flag)
{
    L l;
    MI_CpuFill8(&l, 0, 0x34);
    *(O **)((u8 *)&l + 0x28) = o;
    if (flag != 0) {
        Text_SetPrimaryArgument(a + 0x2ee0);
        l.h24 = 0x90d0;
        l.b0 = 1;
    } else {
        l.h24 = 0xa839;
        l.h2c = 3;
    }
    MI_CpuFill8(&l, 0, 0x24);
    l.f0 = 1;
    l.fc = 0;
    l.f18 = 0;
    l.f1c = 1;
    l.h10 = 0x7fff;
    l.h12 = 0x7fff;
    l.f4 = 0;
    l.f8 = 1;
    l.f0 = 1;
    l.a3 = 1;
    l.a0 = 1;
    o->fd0 = UiWindow_CreateMessageRequest(&l);
    UiWindow_OpenRequest();
    Sound_PlayMenuEffect(1);
    UiWindow_SetChildChoiceRequestCurrentSuppressed(1);
}
