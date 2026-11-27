#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 b6;
    u8 pad7;
    u32 f8;
    u8 bc;
    u8 bd;
    u8 pade[2];
    u32 f10;
    u32 f14;
    u32 f18;
    u16 h1c;
    u8 pad1e[6];
    u32 flag : 1;
} Req;

extern void MI_CpuFill8(void *, u32, u32);
extern u32 Text_ResolveSubstitution(u32, u32 *);
extern void Msg_GetString(u16, void *, void *);
extern void Obj_CreateTileText(void *);

void AuctionSub_CreateTextWithCentering(u32 a, s32 b, s32 c, u32 d)
{
    Req r;

    MI_CpuFill8(&r, 0, 0x28);
    r.f18 = 1;
    r.f10 = 0;
    r.x = b << 3;
    r.y = c << 3;
    r.z = 0;
    r.b6 = 0;
    r.flag = d;
    if (a == 1) {
        r.f8 = Text_ResolveSubstitution(a, 0);
    } else {
        Msg_GetString(a, &r.f8, &r.f14);
        r.h1c = a;
    }
    r.bc = 0;
    r.bd = 0;
    r.f10 = 0;
    r.f18 = 1;
    Obj_CreateTileText(&r);
}
