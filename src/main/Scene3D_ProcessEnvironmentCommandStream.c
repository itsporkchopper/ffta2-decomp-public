#include "types.h"
typedef struct { s32 f0 : 1; } Fl;
typedef struct { u8 p[0x40]; Fl fl; } S;
extern void Scene3D_InitEnvironmentCommandReader();
extern u32 Scene3D_ExecuteEnvironmentCommand(S *s, void *rd);
u32 Scene3D_ProcessEnvironmentCommandStream(S *s, u32 a, u32 *rd)
{
    if (*rd == 0) {
        Scene3D_InitEnvironmentCommandReader(rd, a);
    }
    do {
        if (Scene3D_ExecuteEnvironmentCommand(s, rd) != 0) {
            return 1;
        }
    } while (((volatile S *)s)->fl.f0 == 0);
    return 0;
}
