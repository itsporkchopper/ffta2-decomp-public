#include "types.h"

typedef struct S {
    u16 h0, h2, h4;
    u8 b6, pad7;
    u32 f8;
    u8 bc, bd, pade[2];
    u32 f10;
    u32 f14;
    u32 f18;
    u16 h1c;
    u8 pad1e[6];
    u32 f24 : 1;
} S;

extern void MI_CpuFill8(void *, u32, u32);
extern u32 Text_ResolveSubstitution(u32, u32 *);
extern void Msg_GetString(u32, void *, void *);
extern void Obj_CreateTileText(void *);

void WorldMapMini_CreateTileTextWithCenterFlag(u32 a, s32 x, s32 y, u32 f)
{
    S s;
    MI_CpuFill8(&s, 0, 0x28);
    s.f18 = 1;
    s.f10 = 0;
    s.h0 = x << 3;
    s.h2 = y << 3;
    s.h4 = 0;
    s.b6 = 0;
    s.f24 = f;
    if (a == 1) { s.f8 = Text_ResolveSubstitution(a, 0); } else { Msg_GetString((u16)a, &s.f8, &s.f14); s.h1c = a; }
    s.bc = 0;
    s.bd = 0;
    s.f10 = 0;
    s.f18 = 1;
    Obj_CreateTileText(&s);
}
