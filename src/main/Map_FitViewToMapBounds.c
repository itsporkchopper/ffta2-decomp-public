#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u8 a; u8 b; u8 pad[2]; u32 flags; u32 x; } E;
typedef struct { u8 pad[0xa8]; u8 f_a8[0x18]; u32 c0; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; } G;
typedef struct { u8 pad[0xc4]; u32 w; } G2;
typedef struct { u32 pad : 10; s32 f : 1; } Q;
extern G *gMapControl;
extern s32 Map_IsLoaded();
extern void Map_GetViewBounds(s16 *);
extern s32 Map_GetTileBounds(u8 *);
extern s32 Map_GetTileInfo(E *, u32, u32);
extern void Map_ProjectTilePosition();
extern Q *SaveData_GetSecondaryBlockThunk();
extern u32 _u32_div_f(u32, u32);
extern s32 _s32_div_f(s32, s32);
extern void Map_SetViewPosition(s32, s32);
extern void Map_SetViewScale(u32);
extern void MI_CpuFill8();
extern void Map_MoveViewPosition();
extern void LineStepper_Init();

void Map_FitViewToMapBounds(u32 a0)
{
    struct { s16 o0c, o0e, o10; s16 r[4]; u8 b[4]; u8 pad[2]; E e; } L;
    s16 mn;
    u32 x, y;
    u32 sc;
    s32 t;

    if (Map_IsLoaded() == 0) return;
    Map_GetViewBounds(L.r);
    mn = 0x300;
    if (Map_GetTileBounds(L.b) != 0) {
        y = L.b[1];
        goto ycond;
ybody:
        x = L.b[0];
        goto xcond;
xbody:
        if (Map_GetTileInfo(&L.e, x & 0xff, y & 0xff) != 0) {
            if ((L.e.flags & 0xd) == 0) {
                Map_ProjectTilePosition(&L.o10, &L.o0e, &L.o0c, (s16)x, L.e.b, (s16)y);
                if (L.o0e < mn) mn = L.o0e;
            }
        }
        x++;
xcond:
        if (x < (u32)(L.b[0] + L.b[2])) goto xbody;
        y++;
ycond:
        if (y < (u32)(L.b[1] + L.b[3])) goto ybody;
    }
    if (mn != 0x300) {
        if (SaveData_GetSecondaryBlockThunk()->f != 0) mn -= 0x40;
        else mn -= 0x20;
        if (mn < L.r[1]) L.r[1] = mn;
    }
    L.r[3] += 4;
    x = L.r[2] - L.r[0];
    y = L.r[3] - L.r[1];
    sc = _u32_div_f(0x100000, x);
    t = _u32_div_f(0xc0000, y);
    if (sc >= (u32)t) sc = t;
    t = 0x100 - ((x * sc) >> 12);
    L.r[0] = L.r[0] - _s32_div_f((t / 2) << 12, sc);
    t = 0xc0 - ((y * sc) >> 12);
    L.r[1] = L.r[1] - _s32_div_f((t / 2) << 12, sc);
    ((G2 *)gMapControl)->w = 0;
    if (a0 <= 1) {
        Map_SetViewPosition(L.r[0], L.r[1]);
        Map_SetViewScale(sc);
        MI_CpuFill8(gMapControl->f_a8, 0, 0x16);
    } else {
        gMapControl->b0 = 1;
        if (gMapControl->b0 != 0) {
            Map_MoveViewPosition(L.r[0], L.r[1], a0, 0, 1);
            LineStepper_Init(gMapControl->f_a8, 0x1000, 0, (s16)sc, (s16)a0);
            gMapControl->c0 = 0;
        } else {
            Map_MoveViewPosition(L.r[0], L.r[1], a0, 0, 0);
            LineStepper_Init(gMapControl->f_a8, 0, 0, 0x4000, (s16)a0);
            gMapControl->c0 = 0x1000 - sc;
        }
        gMapControl->b3 = 1;
        gMapControl->b1 = 1;
    }
    gMapControl->b2 = 1;
}
