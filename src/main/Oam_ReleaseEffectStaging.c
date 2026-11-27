#include "types.h"

typedef struct {
    u32 f0;
    u32 f4[2];
    u32 pad;
    u32 f10;
} G;

extern G *data_02128fac;
extern void Mem_FreeThunk(u32 a);

void Oam_ReleaseEffectStaging(void)
{
    u8 i;
    if (data_02128fac == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (data_02128fac->f4[i] != 0) {
        Mem_FreeThunk(data_02128fac->f4[i]);
    }
    i = i + 1;
cond:
    if (i < 2) goto body;
    if (data_02128fac->f10 != 0) {
        Mem_FreeThunk(data_02128fac->f10);
    }
    Mem_FreeThunk((u32)data_02128fac);
    data_02128fac = 0;
}
