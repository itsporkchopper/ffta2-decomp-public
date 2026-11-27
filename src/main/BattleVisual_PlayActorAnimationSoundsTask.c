#pragma opt_lifetimes off
#include "types.h"

typedef struct { u32 f0; u16 h4; } P;
typedef struct { u8 pad0[8]; P *f8; void (*wait)(u32 n); } V;
typedef struct { u8 pad0[0xc]; void (*wait)(u32 n); } W;

extern u16 *ItemData_GetRecord(u32 a);
extern s32 UnitActor_CollectFirstLayerAnimationEvents(void *buf, u32 a);
extern s32 Array_ContainsS16(s16 *p, s32 n, s32 v);
extern void Sound_PlayBattleEffect(u32 a);

void BattleVisual_PlayActorAnimationSoundsTask(V *vv)
{
    u8 buf[0x20];
    u8 *bp;
    s32 r7;
    u32 r8;
    u32 r9;
    u32 r10;
    P *p;
    u32 r4;
    V *v;
    r8 = 0;
    r9 = r8;
    v = vv;
    p = v->f8;
    r4 = p->f0;
    switch (*ItemData_GetRecord(p->h4)) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        r10 = 0x47;
        break;
    case 17: case 19: case 20:
        r10 = 0x4c;
        break;
    default:
        r10 = 0x57;
        break;
    }
    bp = (u8 *)buf;
    for (;;) {
        r7 = UnitActor_CollectFirstLayerAnimationEvents(bp, r4);
        if (r8 == 0) {
            if (Array_ContainsS16((s16 *)bp, r7, 0xb) != 0) {
                r8 = 1;
                Sound_PlayBattleEffect(r10);
            }
        }
        if (r9 == 0) {
            if (Array_ContainsS16((s16 *)bp, r7, 0x10) != 0) {
                Sound_PlayBattleEffect(0x57);
                r9 = 1;
            }
        }
        ((W *)v)->wait(1);
    }
}
