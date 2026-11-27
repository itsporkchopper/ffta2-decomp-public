#pragma opt_lifetimes off
#pragma opt_propagation off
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

typedef struct {
    E t[8];
    u8 pad[4];
    u8 f;
} G;

extern G gEfxMapHandleEntries;
extern void EfxMap_BeginResourceLoad(E *);
extern s32 Efx_PollLoadRequest(u32);
extern void EfxMap_ImportLoadedResource(E *);
extern s32 EfxMap_TryFinishLoadRelease(E *);

#pragma opt_strength_reduction off
void EfxMap_UpdateLoads(void)
{
    s32 i;
    E *e;
    s32 j;
    s32 k;

    i = 0;
    goto cond;
body:
    if (gEfxMapHandleEntries.t[i].a == 0) {
        return;
    }
    e = &gEfxMapHandleEntries.t[i];
    switch (e->st) {
    case 1:
        if (gEfxMapHandleEntries.f == 0) {
            EfxMap_BeginResourceLoad(e);
        }
        break;
    case 2:
        if (Efx_PollLoadRequest(e->e) != 0) {
            e->st = 3;
        }
        break;
    case 3:
        EfxMap_ImportLoadedResource(e);
        break;
    case 4:
        if (EfxMap_TryFinishLoadRelease(e) == 1) {
            j = i;
            goto cond2;
        body2:
            k = j;
            j++;
            gEfxMapHandleEntries.t[k] = gEfxMapHandleEntries.t[j];
        cond2:
            if (j < 7) goto body2;
            gEfxMapHandleEntries.t[7].a = 0;
            i--;
        }
        break;
    }
    i++;
cond:
    if (i < 8) goto body;
}
