#include "types.h"
typedef struct { s32 f0 : 1; } Fl;
typedef struct { u8 p[0x40]; Fl fl; } S;
extern void func_020d3be4();
extern u32 func_020d3f10(S *s, void *rd);
u32 Scene3D_ProcessEnvironmentCommandStream(S *s, u32 a, u32 *rd)
{
    if (*rd == 0) {
        func_020d3be4(rd, a);
    }
    do {
        if (func_020d3f10(s, rd) != 0) {
            return 1;
        }
    } while (((volatile S *)s)->fl.f0 == 0);
    return 0;
}
