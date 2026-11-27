#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; } Fl;
typedef struct { u8 p[2]; u16 h2; u16 h4; u16 h6; } Ent;
typedef struct { Fl fl; } Er;
typedef struct { u8 p[0x28]; Er *p28; } Ee;
typedef struct { u8 p[0xc]; Ent e[1]; } Tab;
typedef struct {
    Tab *tab;
    u8 p4[0x36];
    u8 f3a;
    u8 p3b[9];
    u8 f44;
    u8 f45;
    u8 p46[0x2a];
    Ee *p70;
    Ee *p74;
    u8 p78[8];
    void *p80;
    void *p84;
} G;

extern G *gScene3DEnvironmentContextPointerStorage;
extern const char gWeatherBinFileNameFmt[];
extern const char gBackdropBinFileNameFmt[];
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern void OS_SPrintf(u8 *, const char *);
extern void *Map_QueueBackgroundReadByName(u8 *);
extern s32 Map_PollPendingFileLoadsComplete(void);
extern s32 Scene3D_PollWeatherAndBackdropLoads(G *);
extern void Scene3D_SortEnvironmentGroups(G *);
extern u8 *Scene3D_GetEnvironmentLayer(u32);
extern void Scene3D_StepWrappingBackgroundMotion(G *, Ee *);
extern void Scene3D_UpdateBackgroundScaleOscillation(Ee *);

void Scene3D_UpdateWeatherAndBackdropState(void)
{
    u8 buf[0x40];
    G *g;
    Ent *ent;
    s32 a, b;
    s32 i;
    Ee *e;
    u8 *q;

    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return;
    }
    g = gScene3DEnvironmentContextPointerStorage;
    switch (g->f44) {
    case 1:
        a = 0;
        ent = &g->tab->e[g->f45];
        b = 0;
        if (ent->h2 != 0xffff) {
            if (g->p80 == 0) {
                OS_SPrintf(buf, gWeatherBinFileNameFmt);
                gScene3DEnvironmentContextPointerStorage->p80 = Map_QueueBackgroundReadByName(buf);
            }
            g = gScene3DEnvironmentContextPointerStorage;
            if (g->p80 != 0) {
                a = 1;
            }
        } else {
            a = 1;
        }
        if (ent->h4 != 0xffff) {
            if (g->p84 == 0) {
                OS_SPrintf(buf, gBackdropBinFileNameFmt);
                gScene3DEnvironmentContextPointerStorage->p84 = Map_QueueBackgroundReadByName(buf);
            }
            g = gScene3DEnvironmentContextPointerStorage;
            if (g->p84 != 0) {
                b = 1;
            }
        } else {
            b = 1;
        }
        if (a != 0 && b != 0) {
            g->f44 = 2;
        }
        break;
    case 2:
        if (Map_PollPendingFileLoadsComplete() == 0) {
            return;
        }
        gScene3DEnvironmentContextPointerStorage->f44 = 3;
        break;
    case 3:
        if (Scene3D_PollWeatherAndBackdropLoads(g) == 0) {
            return;
        }
        Scene3D_SortEnvironmentGroups(gScene3DEnvironmentContextPointerStorage);
        gScene3DEnvironmentContextPointerStorage->f44 = 4;
        break;
    case 5:
        if (g->p74 == 0) {
            return;
        }
        q = Scene3D_GetEnvironmentLayer(1);
        if (q == 0) {
            return;
        }
        if (q[6] <= 1) {
            return;
        }
        i = 0;
        e = gScene3DEnvironmentContextPointerStorage->p74;
        goto c;
    b:
        if (e->p28 != 0) {
            if (e->p28->fl.f0) {
                Scene3D_StepWrappingBackgroundMotion(gScene3DEnvironmentContextPointerStorage, e);
            }
            if (e->p28->fl.f1) {
                Scene3D_UpdateBackgroundScaleOscillation(e);
            }
        }
        i++;
        e++;
    c:
        if (i < gScene3DEnvironmentContextPointerStorage->f3a) goto b;
        break;
    }
}
