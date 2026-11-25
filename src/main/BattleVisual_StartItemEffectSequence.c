#include "types.h"

typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u16 f12_0 : 3; u16 f12_3 : 5; } Q;
typedef struct { u8 pad[8]; u8 *f08; Q *f0c; u8 pad2[0x10]; u16 f20; } O;
typedef struct { u8 pad[0x16]; u8 pad16a : 4; u8 f16_4 : 1; } R;
typedef struct { u8 pad[4]; u16 f4; } T;
typedef struct { void *f0; u8 pad[4]; u16 f8; } V;

extern u32 Battle_GetUnitBySlotIndex(u32 v);
extern void BattleVisual_GetEffectiveAbilityId(Q *q);
extern R *func_020cb14c(void);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern V *BattleVisual_FindItemEffectResourceEntry(u32 a, u8 *b);
extern void func_020d6c9c(u32 v);
extern s32 func_02048b6c(u32 v);
extern void func_02024750(void *a, s32 b, u32 c, void *d, u32 e, u32 f);
extern s32 func_0207d4b4(u32 v);
extern void Sound_PlayBattleEffect(u32 v);
extern s32 func_02048b24(u32 v);
extern s32 func_02048b50(u32 v);

void BattleVisual_StartItemEffectSequence(O *o, u32 b, u8 c, T *t) {
    u8 x9, x8;
    u32 r5;
    R *r4;
    V *v;
    r5 = Battle_GetUnitBySlotIndex(c);
    BattleVisual_GetEffectiveAbilityId(o->f0c);
    r4 = func_020cb14c();
    x9 = o->f0c->f10;
    x8 = o->f0c->f11;
    Unit_GetTilePosition(r5, &x9, &x8);
    v = BattleVisual_FindItemEffectResourceEntry(o->f20, o->f08 + 0xc);
    if (v == 0) return;
    if (r4->f16_4 == 0) return;
    if (t->f4 & 0x2000) func_020d6c9c(0x4000);
    else func_020d6c9c(0x1000);
    func_02024750(v->f0, func_02048b6c(o->f20) != 0 ? 6 : 4, b, &c, 1, 0);
    if (o->f0c->f12_3 != 0) return;
    if (func_0207d4b4(o->f20) == 0) {
        Sound_PlayBattleEffect(v->f8);
        return;
    }
    if (func_02048b24(o->f20) != 0) {
        Sound_PlayBattleEffect(0x22);
        return;
    }
    if (func_02048b50(o->f20) == 0) return;
    Sound_PlayBattleEffect(0x12);
}
