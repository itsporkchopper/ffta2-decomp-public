#include "types.h"
#pragma opt_propagation off
extern const s16 data_02114774[];
extern void G3_RotZ(s32 a, s32 b, s32 c);
extern s32 G3X_GetClipMtx(void *p);
extern void MTX_Copy44To43_(void *p, s32 q);
extern void func_0203c118(void);
extern void G3_LoadMtx44(void);
void Sprite_ApplyDrawTransform(s32 p, s32 b, s32 c, s32 d, s32 e, s32 f, u32 flags, u16 ang)
{
    u32 buf[16];
    u16 t = ang;
    s32 i;
    s32 j;
    if (p != 0) {
        *(vu32 *)0x4000440 = 0;
        *(vu32 *)0x4000454 = 0;
        *(vu32 *)0x4000440 = 2;
        *(vu32 *)0x4000444 = 0;
        *(vu32 *)0x4000454 = 0;
    }
    if (flags & 2) t = 0x10000 - ang;
    if (flags & 4) t = 0x10000 - t;
    i = (t >> 4) * 2;
    *(vu32 *)0x4000470 = b;
    *(vu32 *)0x4000470 = c;
    *(vu32 *)0x4000470 = 0;
    j = data_02114774[i + 1];
    G3_RotZ(data_02114774[i], j, 0);
    *(vu32 *)0x400046c = e;
    *(vu32 *)0x400046c = f;
    *(vu32 *)0x400046c = 0x80000;
    if (p == 0) return;
    while (G3X_GetClipMtx(buf) != 0) {}
    MTX_Copy44To43_(buf, p);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    func_0203c118();
    G3_LoadMtx44();
    *(vu32 *)0x4000440 = 2;
}
