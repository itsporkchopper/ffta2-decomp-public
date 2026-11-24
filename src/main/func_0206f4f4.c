#include "types.h"
typedef struct { u32 f0; u8 f4; u8 pad[3]; u32 f8; u32 fc; } G;
extern G gBattleControl;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
extern void *func_02042798(u32 a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_02049108(void *a, void *b, s32 c);
extern void func_020477e0(void);
extern void func_020440a0(void);
extern void func_02049168(void *a, void *b, void *c, void *d, s32 e, s32 f);
extern void SpriteResource_InitCache(void *a, void *b, void *c, void *d);
extern void SpriteAnim_InitManager(void *a, void *b);
extern void func_02057918(void *a, void *b);
extern void func_020fa8e0(void *a, void *b);
extern void func_02022e8c(s32 a);
extern void func_020491e4(void *a, void *b);
extern u8 gBattleAtProcessPath[], gBattleNaUnitAnimTablePath[], gBattleNaSplashPath[], gBattleNaShadowPath[], gBattleNaXLShadowPath[];
extern void func_0206f2c4(void), func_0206f360(void), func_0206f388(void), func_0206f3f4(void), func_0206f474(void);
extern void func_02042700(void), Mem_AllocHeap5(void), Mem_AllocHeap5Tail(void);
void func_0206f4f4(M *m)
{
    struct { u8 st[12]; u8 buf[0x140]; } l;
    u8 *r4;
    u8 f;
    gBattleControl.f0 = 0;
    MI_CpuFill8(l.buf, 0, 0x140);
    func_02049108(l.st, l.buf, 8);
    gBattleControl.f8 = 0;
    func_020477e0();
    func_020440a0();
    func_020440a0();
    r4 = func_02042798(0xc950);
    MI_CpuFill8(r4, 0, 0xc950);
    *(u32 *)(r4 + 0xc944) = *(u32 *)0x027ffc3c;
    *(u32 *)(r4 + 0xc948) = 0x5d588b65;
    *(u32 *)(r4 + 0xc94c) = 0x269ec3;
    func_02049168(l.st, gBattleAtProcessPath, func_0206f2c4, r4, 0xa9, 0x1000);
    func_02049168(l.st, gBattleNaUnitAnimTablePath, func_0206f360, r4, 0xa9, 0x1000);
    func_02049168(l.st, gBattleNaSplashPath, func_0206f388, r4, 0xa9, 0x1000);
    func_02049168(l.st, gBattleNaShadowPath, func_0206f3f4, r4, 0xa9, 0x1000);
    SpriteResource_InitCache(r4, func_02042700, Mem_AllocHeap5, Mem_AllocHeap5Tail);
    SpriteAnim_InitManager(r4 + 0x3dec, r4);
    func_02057918(r4 + 0x9db8, r4 + 0x3dec);
    for (;;) {
        f = gBattleControl.f4;
        if (f & 1) break;
        m->cb(1);
    }
    if (f & 2) {
        func_02049168(l.st, gBattleNaXLShadowPath, func_0206f474, r4, 0xa9, 0x1000);
    }
    func_020fa8e0(r4 + 0xc728, m);
    func_02022e8c(0);
    func_020491e4(l.st, m);
    *(void **)(r4 + 0xc90c) = m;
    *(u8 **)&gBattleControl = r4;
}
