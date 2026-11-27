#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u32 f7c;
    u8 b80;
    u8 pad81;
    u8 b82;
    u8 pad83[0x98 - 0x83];
    u32 f98;
    u8 pad9c[0xac - 0x9c];
    u32 fac;
} O;

typedef struct {
    u32 f0;
    void **f4;
} Msg;

typedef struct {
    u32 f0;
    u8 pad4[2];
    u8 b6;
    u8 b7;
} A;

typedef struct {
    A *f0;
    u32 *f4;
    u32 f8;
} B;

extern void UiWindow_ResetRequestState(void *o);
extern void UiSequence_ProcessCommands(void *o);
extern void UiWindow_BeginBattleClearSequenceChild(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleBattleClearSequenceChildMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1: {
        B *b = (B *)m->f4;
        A *a = b->f0;
        u32 *c = b->f4;
        UiWindow_ResetRequestState(o);
        o->f7c = b->f8;
        o->b80 = a->b7;
        o->b82 = a->b6;
        o->f98 = a->f0;
        o->fac = *c;
        UiWindow_BeginBattleClearSequenceChild(o);
        break;
    }
    case 8:
        UiSequence_ProcessCommands(o);
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
