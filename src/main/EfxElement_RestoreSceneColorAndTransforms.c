#include "types.h"
typedef struct {
    u8 p0[0xfc];
    u8 fc;
    u8 pd;
    u8 fe;
    u8 ff0 : 1;
    u8 ff1 : 1;
} R;
typedef struct {
    u8 p0[0x10];
    R *f10;
    u8 p14[0x200 - 0x14];
    u8 p200[0x24];
    u16 h224;
    u8 p226[0];
} O;
extern void Map_SetLayerColor(s32 a, s32 b);
extern void Map_SetLayerColorIntensity(s32 a, s32 b);
extern void Map_SetLayerColorMode(s32 a, s32 b);
extern s32 func_02026ed0(void);
extern void func_0208ffa4(s32 a, s32 b);
extern void func_0208fc84(s32 a, s32 b, s32 c);
extern void func_0208fd1c(s32 a, s32 b);
extern void func_0206fbdc(s32 a, s32 b);
extern void func_0206fc10(s32 a);
extern void func_020a0800(s32 a, s32 b);
extern void func_020a0810(s32 a);
void EfxElement_RestoreSceneColorAndTransforms(u8 *o)
{
    R *r = *(R **)(o + 0x10);
    if (r->ff0 == 0 && r->fe != 0) {
        if (r->fc & 1) {
            Map_SetLayerColor(0, 0x7fff);
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
        }
        if (r->fc & 2) {
            Map_SetLayerColor(2, 0x7fff);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
        }
        if (r->fc & 4) {
            Map_SetLayerColor(1, *(u16 *)(o + 0x224));
            if (func_02026ed0() == 0) {
                func_0208ffa4(1, o[0x226]);
            }
            Map_SetLayerColorIntensity(1, o[0x227]);
            Map_SetLayerColorMode(1, 0);
        }
    }
    if (r->ff1 == 0) {
        func_0208fc84(0, 0, 0);
        func_0208fd1c(0, 0);
        func_0208fc84(1, 0, 0);
        func_0208fd1c(1, 0);
        func_0206fbdc(0, 0);
        func_0206fc10(0);
        func_020a0800(0, 0);
        func_020a0810(0);
    }
}
