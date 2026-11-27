#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 b0c; u8 st; u8 pad2[2]; u32 f10; u16 h14; u8 b16; u8 b17; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern struct { u32 f0, f4, f8; R *fc; u32 f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
extern R *EventScript_CreateTask(s32 a, void *b, s32 c, s32 d);
extern void EventMessage_UpdateGroup40UnitMessageTask(void);
extern u32 Unit_GetProperty(u32 o, u32 m);
extern s32 Unit_GetDataProperty(u32 o, u32 k);
extern s32 Unit_GetDirection(u32 o);
extern u32 Unit_GetFaceTextureId(u32 o);
extern void EventScript_EnsureChoiceFaceTexture(u32 a, u32 b);
extern u32 Rand_NextU32(s32 a);
static inline BOOL zero6(u32 o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL nz4(u32 o) {
    return Unit_GetProperty(o, 4) != 0;
}
void EventMessage_StartGroup40UnitMessageTask(u32 arg)
{
    R *r;
    O *o;
    u8 fl;
    u32 a;
    u32 f;
    u32 q;
    if (gEventMessageSegmentedTextPanelExitRequested.fc != 0) return;
    r = EventScript_CreateTask(0x18, EventMessage_UpdateGroup40UnitMessageTask, 0x84, 0);
    gEventMessageSegmentedTextPanelExitRequested.fc = r;
    o = r->o;
    o->st = 0;
    o->f8 = arg;
    o->f10 = 0x28;
    o->b17 = 1;
    o->b16 = 1;
    fl = (Unit_GetProperty(arg, 8) & 1) != 0;
    if (!zero6(arg)) {
        switch (Unit_GetDirection(arg)) {
        case 0: o->b16 = 1; break;
        case 2: o->b16 = 0; break;
        case 3: o->b16 = 2; break;
        case 1: o->b16 = 3; break;
        default: o->b16 = 1; break;
        }
    }
    if (o->b17 != 0) {
        if (Unit_GetDataProperty(arg, fl ? 0x50 : 0x4f) == 0) o->b17 = 0;
    }
    if (o->b17 != 0) {
        f = (o->b16 & 1) != 0; q = Unit_GetFaceTextureId(arg); EventScript_EnsureChoiceFaceTexture(q, f);
    }
    o->h14 = 0x9c40;
    a = Unit_GetDataProperty(arg, 0xb5) & 0xff;
    if (!nz4(arg)) {
        u32 x = Rand_NextU32(0);
        a = (a + (u8)(x % 3)) & 0xff;
    }
    o->h14 = o->h14 + a;
}
