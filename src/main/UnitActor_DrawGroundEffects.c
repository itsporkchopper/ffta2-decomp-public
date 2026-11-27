#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_lifetimes off
typedef struct { u8 pad[0xa]; s16 f0a; s16 f0c; } S38;
typedef struct { u8 pad[0x38]; S38 *f38; u8 pad2[0x24]; s8 f60; u8 pad3[0xe1]; u8 f142; u8 pad4; u32 f144; u16 f148; u16 f14a; } P;
typedef struct { u8 pad[0x10]; P *p; } Q;
typedef struct {
    u8 pad0[0x2c]; u32 f2c; s16 f30; s16 f32; s16 f34; u8 pad1[0x16];
    u32 f4c; u8 pad2[0x0a]; u8 f5a; u8 pad3; s16 f5c; u8 pad4[2]; u16 f60; u8 pad5[2]; u32 f64;
    u8 pad6[0xc]; Q *f74; u8 pad7[0x50]; s16 fc8; s16 fca; s16 fcc; s16 fce; u8 pad8[0xa];
    u16 fda; u8 pad9[0x13]; u8 fef; u8 padA[4]; u8 ff4;
} O;
extern const u16 gUnitActorGroundEffectFrames3To5[];
extern const u16 gUnitActorGroundEffectFrames6To8[];
extern const u16 gUnitActorGroundEffectFrames9To11[];
extern const u16 gUnitActorDefaultGroundEffectFrames[];
extern u32 UnitActor_GetUnit(O *);
extern BOOL UnitActor_ShouldSkipGroundEffectsForUnit(u32);
extern BOOL Map_GetTileInfo(u8 *, u32, u32);
extern s32 Map_GetSurfaceHeightAtWorldPosition(s32, s32);
extern void UnitActor_UpdateProjectedPositionAndDepth(O *, s32, s32, s32, u32, s16 *);
extern BOOL UnitActor_IsBaseOrFlagAnimationId(u32);
extern s32 Unit_ResolveSpriteResource(u32, u32);
extern BOOL UnitActor_IsFogEnabled(O *);
extern void SpriteFrame_DrawTransformed(void *, s32, s32, s32, s16, s32, s32, u32, s8, s32, u8, s32, s16 *, u16, s16, u16, s32);
extern s32 SpriteFrame_DrawUnrotated(s32, s32, s32, s32, s16, s32, s8, s32, u8, s32, s32);
extern BOOL SpriteAnim_ResourceDisablesDirectionFlips(u32);
extern u8 func_02065d80(u32);
typedef struct { u8 pad[4]; u32 f4; u8 b0, b1; u8 pad2[2]; } SB;
void UnitActor_DrawGroundEffects(u8 *a, O *o)
{
    SB sb1;
    s16 x;
    s32 z;
    s32 tx;
    s32 y;
    s32 tz;
    s32 r6;
    u32 fl;
    u32 fl2;
    SB sb;
    if (UnitActor_ShouldSkipGroundEffectsForUnit(UnitActor_GetUnit(o))) return;
    x = o->f30;
    z = o->f34;
    tz = z / 32;
    tx = x / 32;
    Map_GetTileInfo((u8 *)&sb1, (u8)tx, (u8)tz);
    r6 = Map_GetSurfaceHeightAtWorldPosition(x, z);
    y = o->f32;
    if (sb1.f4 & 4) return;
    fl = o->fda;
    if (!(fl & 0x4000)) {
        if (!(o->f2c & 1)) return;
    }
    if (fl & 4) {
        const u16 *tab;
        u32 r5;
        u32 r7;
        u32 m;
        UnitActor_UpdateProjectedPositionAndDepth(o, x, r6, z, 1, 0);
        r5 = 1;
        if (o->f74) {
            if (UnitActor_IsBaseOrFlagAnimationId(o->f74->p->f14a)) r5 = 0;
        }
        fl2 = o->fda;
        if (fl2 & 0x400) r5 = 0;
        if (o->ff4 & 0x80) r5 = 0;
        if (r5) return;
        r5 = (fl2 & 0x100) != 0;
        switch (Unit_ResolveSpriteResource(UnitActor_GetUnit(o), r5)) {
        case 0x68: case 0x6a: case 0x86:
            tab = gUnitActorGroundEffectFrames3To5; m = 4; break;
        case 0x6e: case 0x70: case 0x71: case 0x77: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: case 0x8b: case 0x8c:
            tab = gUnitActorGroundEffectFrames6To8; m = 4; break;
        case 0x6b: case 0x6c: case 0x78: case 0x79: case 0x8a:
            tab = gUnitActorGroundEffectFrames9To11; m = 4; break;
        default:
            tab = gUnitActorDefaultGroundEffectFrames; m = 4; break;
        }
        {
            r6 = o->f74->p->f60;
        lp:
            if ((u32)r6 >= m) {
                r6 = (u16)(r6 - m);
                goto lp;
            }
            r7 = 1;
            if (UnitActor_IsFogEnabled(o)) r7 |= 0x40000;
            if (o->f74->p->f142 == 2 || o->f74->p->f142 == 3) r7 |= 2;
            SpriteFrame_DrawTransformed(*(void **)(a + 0x269c), tab[r6], o->fc8, o->fca, o->fcc, o->f4c, 0x1000, r7, 0, 0x15, o->f5a, 0, 0, 0, 8, o->f60, (s16)(o->f64 - 5 + o->f5c));
        }
        return;
    } else {
        s16 s6;
        u32 r7;
        u32 r8;
        u32 r11;
        u32 r9;
        s32 r3;
        u32 r5;
        s32 s34;
        s34 = 0;
        r8 = 1;
        if (y < r6) r6 = y;
        UnitActor_UpdateProjectedPositionAndDepth(o, x, r6, z, 0, &o->fce);
        r5 = func_02065d80(UnitActor_GetUnit(o));
        if (r5 <= 1) {
            r9 = *(u32 *)(a + 0x26a4);
            r11 = 0;
            Map_GetTileInfo((u8 *)&sb, (u8)tx, (u8)tz);
            if (r5 == 0) {
                r7 = r11;
                if (sb.f4 & 0x40) {
                    if (sb.b0 == 1) r7 = 1; else r7 = 2;
                    if (sb.b1 == 3) r8 |= 2;
                }
            } else {
                r7 = 3;
                if (sb.f4 & 0x40) {
                    if (sb.b0 == 1) r7 = 4; else r7 = 5;
                    if (sb.b1 == 3) r8 |= 2;
                }
            }
        } else {
            r9 = *(u32 *)(a + 0x26a8);
            r11 = 1;
            r7 = 0;
            if (o->f74 && o->f74->p->f38) {
                u32 f5;
                P *p = o->f74->p;
                f5 = p->f144;
                if (p->f142 > 1) f5 ^= 2;
                f5 ^= o->f2c & 0xe00006;
                x = o->f74->p->f38->f0a;
                s6 = o->f74->p->f38->f0c;
                if (SpriteAnim_ResourceDisablesDirectionFlips(o->f74->p->f148)) f5 &= ~6;
                if (f5 & 2) x *= -1;
                if (f5 & 4) s6 *= -1;
                if (f5 & 0x200000) x *= -1;
                if (f5 & 0x400000) s6 *= -1;
                if (f5 & 0x800000) x = s6;
                s34 = x;
            }
            if (!SpriteAnim_ResourceDisablesDirectionFlips(Unit_ResolveSpriteResource(UnitActor_GetUnit(o), 1))) {
                if (o->f74) {
                    if (o->f74->p->f142 >= 2) r8 |= 2;
                }
            }
        }
        r5 = o->fda;
        if (r5 & 0x4000) r3 = o->fef;
        else if (r5 & 0x40) r3 = o->fef;
        else r3 = (o->fef * o->f5a) / 31;
        if (r9 == 0) return;
        if (r3 <= 0) return;
        {
            u8 t;
            s8 zz = 0;
            s32 sel;
            s32 c = o->fcc;
            r6 = o->f5c;
            switch (r5 & 2) {
            default:
                sel = 0x16;
                break;
            case 0:
                sel = 0x15;
                break;
            }
            t = r3;
            if (r6 >= 0) r6 = 0;
            SpriteFrame_DrawUnrotated(r9, r7, (s16)(o->fc8 + s34), o->fca, (s16)(c + r6), r8, zz, sel, t, r11, (u32)&o->fce);
        }
    }
}
