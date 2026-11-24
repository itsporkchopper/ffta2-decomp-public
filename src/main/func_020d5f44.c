#include "types.h"

typedef struct {
    u8 p0[0x44];
    u8 f44;
    u8 p45[0x2b];
    void *p70;
    void *p74;
    u8 p78[8];
    void *p80;
    void *p84;
} G;

extern G *data_021315e4;
extern s32 func_020d3d18(void);
extern void UiTexture_Release(void *);
extern void Mem_Free(void *);

static inline void fr(void *p)
{
    if (p != 0) {
        Mem_Free(p);
    }
}

BOOL func_020d5f44(void)
{
    if (func_020d3d18() == 0) {
        return 0;
    }
    if (data_021315e4->f44 != 5) {
        return 0;
    }
    if (data_021315e4->p70 != 0) {
        UiTexture_Release(data_021315e4->p70);
        data_021315e4->p70 = 0;
    }
    if (data_021315e4->p80 != 0) {
        fr(data_021315e4->p80);
        data_021315e4->p80 = 0;
    }
    if (data_021315e4->p84 != 0) {
        fr(data_021315e4->p84);
        data_021315e4->p84 = 0;
    }
    if (data_021315e4->p74 != 0) {
        fr(data_021315e4->p74);
        data_021315e4->p74 = 0;
    }
    data_021315e4 = 0;
    return 1;
}
