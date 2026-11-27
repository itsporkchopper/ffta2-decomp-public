#include "types.h"

typedef struct P {
    u8 p0[0x74];
    void *f74;
} P;

typedef struct C {
    u8 p0[0xc];
    void (*fn)(s32 a);
} C;

extern P *UnitActor_FindByUnit(s32 a);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern void Map_WorldToTilePositionVector(u8 *out, u8 *in);
extern void Map_ProjectTileSurfacePositionUnadjustedDepth(s16 *a, s16 *b, s16 *c, s32 d, s32 e);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, s32 c);
extern s32 Battle_GetCameraMoveState(void);

void Battle_MoveCameraToUnitAndWait(s32 a, s32 id, s32 unused, C *c)
{
    u8 buf[4];
    s16 o1, o2, o3;
    P *p;
    s32 x, y;

    p = UnitActor_FindByUnit(a);
    if (p == 0) return;
    if (p->f74 == 0) {
        x = (u8)Unit_GetBattleSlotProperty(id, 0x2e);
        y = (u8)Unit_GetBattleSlotProperty(id, 0x2f);
    } else {
        Map_WorldToTilePositionVector(buf, (u8 *)p + 0x30);
        x = buf[0];
        y = buf[2];
    }
    Map_ProjectTileSurfacePositionUnadjustedDepth(&o1, &o2, &o3, x, y);
    Battle_StartFourPointCameraMove(o1 - 0x80, o2 - 0x78, 0x1e);
    x = 1;
w:
    if (Battle_GetCameraMoveState() != 0) {
        c->fn(x);
        goto w;
    }
}
