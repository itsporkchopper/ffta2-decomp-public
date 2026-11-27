#include "types.h"

typedef struct E {
    u8 p0[0xc];
    void (*fn)(s32 a);
} E;

typedef struct O {
    u8 p0[0x30];
    u16 h30, h32, h34;
    u8 p36[0x4a];
    u16 h80, h82, h84;
    u8 a : 1;
    u8 b : 1;
    u8 pad87;
    u32 f88;
    u8 p8c[0x4e];
    u16 hda_0 : 1;
    u16 hda_1 : 1;
} O;

typedef struct V3 { s32 x, y, z; } V3;

typedef struct W {
    u8 y4, x5;
    s16 s6, s8, sa, sc, se, s10, s12;
    u8 pad14[4];
    s32 buf18[3];
    V3 v24;
    V3 v30;
    s32 p[12];
} W;

extern void Map_GetViewPosition(s16 *a, s16 *b);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_GetUnit(O *o);
extern void UnitActor_QueueStateAnimationByUnit(u8 *a, s32 b, s32 c);
extern void UnitActor_GetTilePosition(O *o, u8 *x, u8 *y);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern void UnitActor_QueueTurnByUnit(s32 a, s32 b, s32 c);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *a, s32 b);
extern s32 UnitActorManager_StepActorMovement(s32 a, O *b);
extern s32 Map_GetSurfaceHeightAtWorldPosition(s32 a, s32 b);
extern void Map_ProjectWorldPositionVector(s16 *out, s16 *in);
extern void Quaternion_InitializeLookAtInterpolation(s32 *p, V3 *a, V3 *b, s32 c, s32 d);
extern void VEC_Subtract(s32 *a, s32 *b, s32 *c);
extern s32 VEC_Mag(s32 *a);
extern s32 Quaternion_StepLookAtMovementFx32(s32 *p, s32 a);
extern void Map_SetViewPosition(s32 a, s32 b);

void UnitActor_RunMovementWithCameraTracking(s32 a, O *b, u8 *c, s32 d, E *e)
{
    W w;
    s32 st, r6, r7, v;
    u8 *tb;
    u16 t0, t1;

    b->h82 = d;
    b->h80 = 0;
    b->h84 = 0;
    b->hda_1 = 1;
    b->a = 0;
    Map_GetViewPosition(&w.s8, &w.s6);
    tb = Battle_GetContext();
    UnitActor_QueueStateAnimationByUnit(tb + 0x1b8 + 0x9c00, UnitActor_GetUnit(b), 1);
    UnitActor_GetTilePosition(b, &w.x5, &w.y4);
    v = Dir_FromDelta((s8)(c[2] - w.x5), (s8)(c[3] - w.y4));
    UnitActor_QueueTurnByUnit(UnitActor_GetUnit(b), v, 4);
    for (;;) {
        tb = Battle_GetContext();
        if (UnitActor_IsQueueEmptyByUnit(tb + 0x1b8 + 0x9c00, UnitActor_GetUnit(b)) != 0) break;
        e->fn(1);
    }
    st = 0;
    for (;;) {
        b->f88 = (u32)c;
        r7 = UnitActorManager_StepActorMovement(a, b);
        b->f88 = 0;
        t0 = b->h30;
        w.sc = b->h32;
        w.sa = t0;
        w.se = b->h34;
        w.sc = Map_GetSurfaceHeightAtWorldPosition(w.sa, w.se);
        if ((s16)b->h32 > w.sc) w.sc = b->h32;
        Map_ProjectWorldPositionVector(&w.s10, &w.sa);
        w.s10 -= 0x80;
        w.s12 -= 0x78;
        if (st == 0) {
            if (w.s10 != w.s8 || w.s12 != w.s6) {
                w.v30.z = 0;
                w.v24.z = 0;
                w.v30.x = w.s10 << 12;
                w.v30.y = w.s12 << 12;
                w.v24.x = w.s8 << 12;
                w.v24.y = w.s6 << 12;
                st = 1;
                Quaternion_InitializeLookAtInterpolation(w.p, &w.v30, &w.v24, 0x14, 0x400);
            }
        } else {
            w.p[4] = w.s10 << 12;
            w.p[5] = w.s12 << 12;
            w.p[6] = 0;
            w.p[9] = 0;
            VEC_Subtract(&w.p[4], &w.p[7], w.buf18);
            if (r7 == 0) w.p[11] = VEC_Mag(w.buf18) / 16;
            else w.p[11] = VEC_Mag(w.buf18) / 8;
            if (w.p[11] >= 0x4000) w.p[11] = 0x4000;
            r6 = Quaternion_StepLookAtMovementFx32(w.p, 0x2000);
            w.s8 = w.p[7] >> 12;
            w.s6 = w.p[8] >> 12;
            if ((w.p[7] & 0xfff) >= 0x800) w.s8++;
            if ((w.p[8] & 0xfff) >= 0x800) w.s6++;
            Map_SetViewPosition(w.s8, w.s6);
        }
        if (r7 != 0 && r6 != 0) break;
        e->fn(1);
    }
    b->hda_1 = 0;
}
