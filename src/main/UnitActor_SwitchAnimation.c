#include "types.h"

typedef struct F10 {
    u8 pad[0x14a];
    u16 h14a;
} F10X;

typedef struct Sl {
    u8 p0[0x10];
    u8 *f10;
} Sl;

typedef struct B {
    u8 pad[0x74];
    Sl *f74;
} B;

extern s32 UnitActor_GetDirection(B *b);
extern s32 UnitActor_LoadAnimation(void *a, B *b, s32 c, s32 e, s32 f, s32 g);
extern void UnitActorManager_SetAnimationPaused(void *a, B *b, s32 x);
extern s32 func_0203eeb8(void *p, s32 d);
extern void UnitActor_ApplyAnimationDirection(B *b, Sl *s, s32 d, s32 x);
extern s32 UnitActor_IsAnimationDirectionCompatible(B *b, Sl *s, s32 d);
extern void SpriteAnim_SetFrame(void *p, s32 x);

#define H4A(s) (*(u16 *)((s)->f10 + 0x14a))
#define B142(s) ((s)->f10[0x142])

s32 UnitActor_SwitchAnimation(void *a, B *b, s32 c, s32 d, s32 e, s32 f, s32 g)
{
    s32 fl = 0;
    if (d == 0xff) d = UnitActor_GetDirection(b);
    if (b->f74 == 0) {
        if (c == 0xff) return 1;
        if (UnitActor_LoadAnimation(a, b, c, e, f, g) != 0) {
            if (b->f74 == 0) return 1;
            UnitActorManager_SetAnimationPaused(a, b, 0);
            if (func_0203eeb8(b->f74->f10, d) == 0) d = 0;
            UnitActor_ApplyAnimationDirection(b, b->f74, d, 1);
            return 1;
        }
        return 0;
    }
    if (H4A(b->f74) != c) {
        if (UnitActor_LoadAnimation(a, b, c, e, f, g) == 0) {
            UnitActorManager_SetAnimationPaused(a, b, 1);
            return 0;
        }
        if (b->f74 == 0) return 1;
        if (H4A(b->f74) != c) {
            UnitActorManager_SetAnimationPaused(a, b, 1);
            return 0;
        }
        fl = 1;
    }
    if (func_0203eeb8(b->f74->f10, d) == 0) d = 0;
    if (b->f74 != 0 && UnitActor_IsAnimationDirectionCompatible(b, b->f74, d) == 0) {
        UnitActor_ApplyAnimationDirection(b, b->f74, d, 0);
        SpriteAnim_SetFrame(b->f74->f10, 0);
        if (fl != 0 || UnitActor_LoadAnimation(a, b, c, e, f, g) != 0) {
            if (b->f74 == 0) return 1;
            UnitActorManager_SetAnimationPaused(a, b, 1);
            return 1;
        }
        return 0;
    }
    if (UnitActor_IsAnimationDirectionCompatible(b, b->f74, B142(b->f74)) == 0) {
        UnitActorManager_SetAnimationPaused(a, b, 1);
        return 0;
    }
    if (fl != 0 || UnitActor_LoadAnimation(a, b, c, e, f, g) != 0) {
        if (b->f74 == 0) return 1;
        if (c == 0xff) {
            b->f74 = 0;
            return 1;
        }
        UnitActorManager_SetAnimationPaused(a, b, 0);
        if (UnitActor_IsAnimationDirectionCompatible(b, b->f74, B142(b->f74)) != 0) return 1;
        UnitActor_ApplyAnimationDirection(b, b->f74, d, 1);
        return 1;
    }
    if (b->f74 == 0) return 0;
    UnitActorManager_SetAnimationPaused(a, b, 1);
    return 0;
}
