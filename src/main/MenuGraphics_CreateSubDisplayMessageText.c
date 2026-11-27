#include "types.h"
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u8 f7; u32 f8; u8 fc; u8 fd; u8 fe[2]; u32 f10; u32 f14; u32 f18; u16 f1c; u8 pad[0x28 - 0x1e]; } S;
extern struct { u32 pad[3]; u32 fc; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern s32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern struct { u8 pad[0x76d]; u8 f76d; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Msg_GetString(u32 a, u32 *b, u32 *c);
extern u32 Obj_CreateTileText(S *s);
extern void EventScript_ReadSelectedMessageRecord(u32 *t);
void MenuGraphics_CreateSubDisplayMessageText(u32 a, u32 b)
{
    S s;
    u32 t[4];
    s32 c;
    MI_CpuFill8(&s, 0, 0x28);
    s.f18 = 1;
    s.f10 = 0;
    MI_CpuFill8(t, 0, 0x10);
    c = gMenuGraphicsSubDisplayTransitionOffsetX[10];
    s.f0 = 0x20;
    s.f2 = 0;
    s.f4 = 0;
    s.f6 = 0;
    if (c != 0) {
        Msg_GetString(b, &s.f8, &s.f14);
    } else {
        t[1] = 0;
        EventScript_ReadSelectedMessageRecord(t);
        if (t[1] == 0) {
            Msg_GetString(0xbb8, &s.f8, &s.f14);
        } else {
            s.f8 = t[1];
            s.f14 = t[2];
        }
    }
    s.fc = 0;
    s.fd = 0;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76d == 1) {
        s.f10 = 5;
    } else {
        s.f10 = 1;
    }
    s.f18 = a;
    gMenuGraphicsLowerSubDisplayTextObjectId.fc = Obj_CreateTileText(&s);
}
