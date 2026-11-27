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
extern s32 Efx_PollLoadRequest(u32);
extern void Efx_CancelLoadRequest(u32);
extern s32 EfxMap_TryFinishLoadRelease(E *);
extern s32 EfxMap_FindSharedResourceGroup(u32, E *);
extern void Efx_ReleaseResourceGroup(u32);
extern void Efx_ReleaseInstance(u32);

s32 EfxMap_TryReleaseEntry(E *e)
{
    switch (e->st) {
    case 0:
        return 0;
    case 1:
        e->a = 0;
        e->st = 0;
        return 1;
    case 2:
        if (Efx_PollLoadRequest(e->e) != 0) {
            EfxMap_TryFinishLoadRelease(e);
            gEfxMapHandleEntries[0xe4] = 0;
            return 1;
        }
        Efx_CancelLoadRequest(e->e);
        e->st = 4;
        return 0;
    case 3:
        EfxMap_TryFinishLoadRelease(e);
        gEfxMapHandleEntries[0xe4] = 0;
        return 1;
    case 4:
        return 0;
    case 5:
        if (EfxMap_FindSharedResourceGroup(e->b, e) == 0) {
            Efx_ReleaseResourceGroup(e->c);
        }
        e->a = 0;
        e->st = 0;
        return 1;
    case 6:
        Efx_ReleaseInstance(e->d);
        if (EfxMap_FindSharedResourceGroup(e->b, e) == 0) {
            Efx_ReleaseResourceGroup(e->c);
            e->d = 0;
        }
        e->a = 0;
        e->st = 0;
        return 1;
    case 7:
        return 0;
    default:
        return 0;
    }
}
