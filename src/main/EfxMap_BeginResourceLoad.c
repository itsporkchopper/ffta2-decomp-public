#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    s8 st;
    u8 pad[3];
} E;

extern u8 gEfxMapHandleEntries[];
extern u32 Efx_GetResourceFileSize(u32, u32);
extern u32 Efx_AcquireLoadRequest(void);
extern void Efx_StartLoadRequest(u32, u32, u32, u32);

s32 EfxMap_BeginResourceLoad(E *e)
{
    if (gEfxMapHandleEntries[0xe4] != 0) {
        e->st = 1;
        return 1;
    }
    e->f = Efx_GetResourceFileSize(2, (u16)e->b);
    e->e = Efx_AcquireLoadRequest();
    Efx_StartLoadRequest(2, (u16)e->b, e->f, e->e);
    e->st = 2;
    gEfxMapHandleEntries[0xe4] = 1;
    return 1;
}
