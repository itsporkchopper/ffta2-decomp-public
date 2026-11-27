#include "types.h"

extern void EfxElementResource_RelocateBaseChannels(void *p, s32 a);
extern void func_0202befc(void *p, s32 a);
extern void EfxElementResource_RelocateAndResolveReferences(void *p, s32 a);
extern void func_0202b9e4(void *p, s32 a);
extern void func_02040e5c(void *p, s32 a);
extern void func_020e7e90(void *p, s32 a);
extern void EfxElementResource_RelocateHBlankWaveCurves(void *p, s32 a);
extern void func_020d0fa4(void *p, s32 a);
extern void func_020d643c(void *p, s32 a);
extern void func_020d6cbc(void *p, s32 a);
extern void func_020f018c(void *p, s32 a);
extern void func_020fa234(void *p, s32 a);

void func_0202bac0(u8 *p, s32 a)
{
    switch (p[0x44]) {
    case 0: EfxElementResource_RelocateBaseChannels(p, a); break;
    case 2: func_0202befc(p, a); break;
    case 5: EfxElementResource_RelocateAndResolveReferences(p, a); break;
    case 0xa2: func_0202b9e4(p, a); break;
    case 13: func_02040e5c(p, a); break;
    case 14: func_020e7e90(p, a); break;
    case 0xd2: EfxElementResource_RelocateHBlankWaveCurves(p, a); break;
    case 0xd4: func_020d0fa4(p, a); break;
    case 0xd5: func_020d643c(p, a); break;
    case 0xd6: func_020d6cbc(p, a); break;
    case 15: func_020f018c(p, a); break;
    case 16: func_020fa234(p, a); break;
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
        break;
    }
}
