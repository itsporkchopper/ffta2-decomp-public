#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern s32 Scene_GetCurrentId(void);
extern void *Task_Create(s32, void *, s32, s32);
extern void func_02057614(void);
extern void func_0206fa3c(void);
extern void func_0206fc34(void);
extern void func_020925dc(void);
extern void func_0208f8f0(void);
extern void func_0208f950(void);
extern void func_0208f96c(void);
extern void func_0208f984(void);
extern void func_0208f990(void);
extern void func_02083fd0(void);
extern void func_020840a0(void);
extern void func_ov000_01ffb4f0(void);
extern void func_020a0820(void);
extern void Scene3D_SetupProjection(void);
extern void func_020f64fc(void);
extern void func_02106c94(void);
extern void func_020f87d0(void);
extern void func_02106558(void);
extern void func_020574dc(void);
extern void MapCursor_UpdateTask(void);
extern void MapCursor_DrawGlobal(void);

void func_02088ebc(s32 m)
{
    G *g = &data_0212ee2c;
    s32 r = Scene_GetCurrentId();
    if (r == 2) {
        g->p[0] = Task_Create(6, func_02057614, 0, 0xaa);
        g->p[1] = Task_Create(6, func_0206fa3c, 0x2000, 0xa8);
        g->p[2] = Task_Create(6, func_0206fc34, 0, 0xb5);
        g->p[3] = Task_Create(6, func_020925dc, 0, 0xab);
    }
    if (r != 7 && r != 10) {
        g->p[4] = Task_Create(6, func_0208f8f0, 0, 0xa6);
        g->p[5] = Task_Create(6, func_0208f950, 0, 0xb2);
        g->p[6] = Task_Create(6, func_0208f96c, 0, 0xb8);
        g->p[7] = Task_Create(6, func_0208f984, 0, 0xb4);
        g->p[8] = Task_Create(6, func_0208f990, 0, 0xb3);
    }
    g->p[9] = Task_Create(0, func_02083fd0, 0, 0xaf);
    g->p[10] = Task_Create(0, func_020840a0, 0, 0xb9);
    g->p[11] = Task_Create(6, func_ov000_01ffb4f0, 0, 0xbb);
    g->p[12] = Task_Create(4, func_020a0820, 0, 0xad);
    g->p[13] = Task_Create(4, Scene3D_SetupProjection, 0, 0xb7);
    if (r == 7 || r == 10) return;
    switch (m) {
    case 2:
        g->p[14] = Task_Create(6, func_020f64fc, 0x1000, 0xb0);
        return;
    case 3:
        g->p[14] = Task_Create(6, func_02106c94, 0x1000, 0xb0);
        return;
    case 4:
        g->p[14] = Task_Create(6, func_020f87d0, 0, 0xb0);
        return;
    case 5:
        break;
    case 6:
        g->p[14] = Task_Create(6, func_02106558, 0, 0xb0);
        return;
    case 7:
        g->p[14] = Task_Create(6, func_020574dc, 0x2000, 0xb0);
        return;
    case 8:
    default:
        g->p[15] = Task_Create(6, MapCursor_UpdateTask, 0, 0xac);
        g->p[16] = Task_Create(6, MapCursor_DrawGlobal, 0, 0xb6);
        return;
    }
}
