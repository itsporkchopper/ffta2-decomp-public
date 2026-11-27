#include "types.h"
typedef struct {
    u8 f0, f1, f2, f3;
    u8 pad4[4];
    u16 f8;
    u8 pada[2];
    u8 fc, fd, fe, ff, f10, f11, f12;
} D;
typedef struct {
    u8 pad0[3];
    u8 f3_0 : 7;
    u8 f3_7 : 1;
    u8 pad4[0x1e];
    u16 f22;
    u8 f24, f25, f26, f27, f28, f29, f2a, f2b, f2c, f2d;
} S;
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern D *SaveData_GetSceneLoadParameters(void);
extern void SaveData_PackSceneEntryParameters(void *, void *);
extern void MI_CpuFill8(void *, u32, u32);
void SaveData_UpdateSceneLoadParameters(S *s) {
    u8 *base = SaveData_GetSecondaryBlockThunk();
    D *d;
    if (s != 0) {
        d = SaveData_GetSceneLoadParameters();
        d->fc = s->f2b;
        d->fd = s->f2c;
        d->f8 = s->f22;
        d->ff = s->f27;
        d->fe = s->f28;
        d->f1 = s->f25;
        d->f3 = s->f26;
        d->f0 = s->f24;
        d->f10 = s->f2d;
        d->f11 = s->f3_7;
        d->f12 = 0;
        SaveData_PackSceneEntryParameters(base + 0x13a0, s);
    } else {
        MI_CpuFill8(base + 0x138c, 0, 0x14);
    }
}
