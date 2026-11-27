#include "types.h"
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u8 f7; u32 f8; u8 fc; u8 fd; u8 fe[2]; u32 f10; u32 f14; u32 f18; u16 f1c; u8 pad[0x28 - 0x1e]; } S;
extern struct { u32 pad[2]; u32 f8; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Msg_GetString(u16 a, u32 *b, u32 *c);
extern u32 Obj_CreateTileText(S *s);
void MenuGraphics_CreateLowerSubDisplayText(u32 a, u16 b)
{
    S s;
    MI_CpuFill8(&s, 0, 0x28);
    s.f18 = 1;
    s.f10 = 0;
    s.f0 = 0x28;
    s.f2 = 0x30;
    s.f4 = 0;
    s.f6 = 0;
    Msg_GetString(b, &s.f8, &s.f14);
    s.fc = 0;
    s.fd = 0;
    s.f10 = 3;
    s.f18 = a;
    s.f1c = b;
    gMenuGraphicsLowerSubDisplayTextObjectId.pad[0] = Obj_CreateTileText(&s);
}
