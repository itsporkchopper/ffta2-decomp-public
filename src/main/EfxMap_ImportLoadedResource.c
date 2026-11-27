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

struct P {
    u8 pad[0x16];
    u8 lo : 4;
    u8 hi : 4;
};

typedef struct {
    u8 pad0[2];
    u8 lo : 4;
    u8 hi : 4;
    u8 pad3[0x1d];
    struct P *ptrs[0x80];
} R;

extern u8 gEfxMapHandleEntries[];
extern void MI_CpuFill8(void *, u32, u32);
extern R *Efx_CreateResourceGroup(void *);
extern u32 Efx_GetLoadBuffer(u32);
extern void Efx_ParseResource(u32, u32);
extern void Efx_ResetLoadRequest(u32);

void EfxMap_ImportLoadedResource(E *e)
{
    u8 buf[0x24c];
    R *r;
    s32 i;

    MI_CpuFill8(buf, 0, 0x24c);
    buf[0] = 3;
    *(u16 *)(buf + 4) = e->b;
    r = Efx_CreateResourceGroup(buf);
    if (r == 0) {
        return;
    }
    e->c = (u32)r;
    Efx_ParseResource(Efx_GetLoadBuffer(e->e), e->f);
    Efx_ResetLoadRequest(e->e);
    i = 0;
    goto cond;
body:
    if (r->ptrs[i] != 0) {
        r->hi = r->ptrs[i]->hi;
        goto done;
    }
    i++;
cond:
    if (i < 0x80) goto body;
done:
    e->st = 5;
    gEfxMapHandleEntries[0xe4] = 0;
}
