#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; } Fl;
typedef struct {
    u8 p0[0x38];
    u8 f38;
    u8 p39[7];
    Fl fl;
    u8 p44[0x28];
    void *p6c;
    void *p70;
    u8 p74[0xc];
    u32 f80;
    u32 f84;
    u8 f88[8];
    u8 f90[8];
} S;

extern const char gScene3DWeatherTextureNameFormatStorage[];
extern s32 Map_PollPendingFileLoadsComplete(void);
extern void OS_SPrintf(u8 *, const char *, u32);
extern void *UiTexture_CreateFromTextureData(void *, u8 *, s32);
extern s32 UiTexture_IsLoadRequestInactive(void *);
extern void Mem_Free(void *);
extern u32 Scene3D_ProcessEnvironmentCommandStream(S *, u32, void *);

u32 Scene3D_PollWeatherAndBackdropLoads(S *s)
{
    u32 a = 1;
    u32 b = 1;
    u8 buf[0x40];

    if (s->fl.f0) {
        if (Map_PollPendingFileLoadsComplete() != 0) {
            OS_SPrintf(buf, gScene3DWeatherTextureNameFormatStorage, s->f38);
            s->p70 = UiTexture_CreateFromTextureData(s->p6c, buf, 4);
            s->fl.f0 = 0;
            s->fl.f1 = 1;
        } else {
            return 0;
        }
    }
    if (s->fl.f1) {
        if (UiTexture_IsLoadRequestInactive(s->p70) == 0) {
            return 0;
        }
        if (s->p6c != 0) {
            Mem_Free(s->p6c);
        }
        s->p6c = 0;
        s->fl.f1 = 0;
    }
    if (s->f80 != 0) {
        a = Scene3D_ProcessEnvironmentCommandStream(s, s->f80, s->f88);
    }
    if (s->f84 != 0) {
        b = Scene3D_ProcessEnvironmentCommandStream(s, s->f84, s->f90);
    }
    return a != 0 && b != 0;
}
