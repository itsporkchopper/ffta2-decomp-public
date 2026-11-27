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
extern s32 Efx_IsLoadRequestFree(u32);

s32 EfxMap_TryFinishLoadRelease(E *e)
{
    if (Efx_IsLoadRequestFree(e->e) == 0) {
        return 0;
    }
    e->a = 0;
    e->st = 0;
    gEfxMapHandleEntries[0xe4] = 0;
    return 1;
}
