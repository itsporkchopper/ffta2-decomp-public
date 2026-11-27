#include "types.h"
#pragma opt_propagation off

typedef struct Nd {
    struct Nd *next;
    u8 pad4[0xc];
    s32 f10;
    s32 f14;
    u16 h18;
    u16 h1a;
    u16 h1c;
    s16 s1e;
} Nd;

typedef struct F {
    u8 pad0[8];
    Nd *head;
} F;

typedef struct R {
    u8 b0;
    u8 b1;
    union { u16 raw; struct { u16 f0 : 1; } bits; } flags;
    u32 pad4[2];
    u32 w0c;
    u32 w10;
    u32 pad14[2];
} R;

typedef struct RB {
    u16 f0 : 1;
} RB;

typedef struct Tk {
    u8 pad0[0x2c];
    u16 h2c;
    u16 pad2e;
    u16 h30;
    u8 pad32[6];
    u32 f38;
} Tk;

typedef struct Ek {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[6];
    u8 nib : 4;
    u8 hi : 4;
    u8 pad1b[0x49];
    u16 h64;
    u8 pad66[2];
    u16 lo8 : 8;
    u16 hi8 : 8;
    u8 pad6a[4];
    s16 s6e;
} Ek;

typedef struct Pl {
    u8 pad0[0x34];
    u16 h34;
    u16 h36;
    u16 h38;
    u16 h3a;
} Pl;

typedef struct Z {
    u8 pad0[0x10];
    s16 s10;
    u8 pad12[10];
    u8 b1c;
} Z;

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(s32, s32, s32, s32, s32, s32, u32, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void Unit_ClearFlagsBlockedByReactionAbility(s32, u32);
extern void Unit_GetNearestFootprintTiles(s32, s32, void *, void *, void *, void *);
extern u32 Unit_GetNthWeapon(s32, s32);
extern s32 ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(u32);
extern void func_020670a8(s32);
extern void Unit_RecordReactionAbilityActivation(s32);
extern s32 Battle_ResolveActionWithWeaponOverride(void *, void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32, s32);
extern u32 UnitType_FindAbilityEntryIndex(u32, u32);
extern u8 *Unit_GetProperty(s32, s32);
extern void AbilityData_GetRecord(u32);
extern u8 *Battle_AppendActionResultNode(void *);
extern Ek *Battle_AppendUnitResultNode(void *, s32, s32);
extern s32 abs(s32);
extern void *Mem_AllocHeap5Tail(u32);
extern u32 List_Append(u32, void *);
extern void SaveData_AdjustBoundedIntCounter(u32);
extern s32 BattleScript_CallUnitOutcomeHook(void *, s32);

void Battle_ResolveQueuedFollowupActions(u8 *a, u8 *b, u8 c, u8 d, s32 e, F *f)
{
    Nd *n;
    s32 v34;
    Nd *prev;
    s32 flag;
    s32 x;
    s32 y;
    struct {
        u8 p74[2];
        u8 p76[2];
        u8 q78[2];
        u8 q7a[2];
        u32 o7c;
        R r;
    } L;

    n = f->head;
    prev = 0;
    goto cond;
body:
    v34 = 0x1000;
    flag = 0;
    if (e == 0) {
        c = (u8)Unit_GetBattleSlotProperty(n->f14, 0x2e);
        d = (u8)Unit_GetBattleSlotProperty(n->f14, 0x2f);
    }
    x = (u8)Unit_GetBattleSlotProperty(n->f10, 0x2e);
    y = (u8)Unit_GetBattleSlotProperty(n->f10, 0x2f);
    if (Battle_CheckReactionAbilityFromUnitFlags(n->f14, n->f10, c, d, (s8)x, (s8)y, n->h1a, &L.o7c) == 0) goto next;
    MI_CpuFill8(&L.r, 0, 0x1c);
    if (e == 0) Unit_ClearFlagsBlockedByReactionAbility(n->f10, n->h18);
    switch (n->h18) {
    case 0x33f:
        v34 = 0x1800;
    case 0x33c:
    case 0x33d:
    case 0x349:
        L.r.w10 = 0;
        L.q7a[0] = x;
        L.q7a[1] = y;
        L.r.w0c = 0x31f;
        L.q78[0] = c;
        L.q78[1] = d;
        Unit_GetNearestFootprintTiles(n->f10, n->f14, L.q7a, L.q78, L.p76, L.p74);
        L.r.b0 = L.p74[0];
        L.r.b1 = L.p74[1];
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(Unit_GetNthWeapon(n->f10, 0)) != 0) L.r.flags.raw |= 0x1000;
        if (e == 0) {
            if (n->f14 != 0) func_020670a8(n->f14);
            Unit_RecordReactionAbilityActivation(n->f10);
        }
        Battle_ResolveActionWithWeaponOverride(a, b, &L.r, n->f10, x, y, n->h18, e, (s32)f, 1, 0, n->h18 != 0x33c, v34, 0);
        flag = 1;
        break;
    case 0x340: {
        s32 t;
        L.r.w0c = n->h1a;
        L.r.w10 = n->h1c;
        L.r.b0 = c;
        L.r.b1 = d;
        L.r.flags.bits.f0 = 1;
        if (e == 0) {
            if (n->f14 != 0) func_020670a8(n->f14);
            Unit_RecordReactionAbilityActivation(n->f10);
        }
        if (prev == 0 || (prev != 0 && n->f10 != prev->f10)) t = 1; else t = 0;
        Battle_ResolveActionWithWeaponOverride(a, b, &L.r, n->f10, x, y, n->h18, e, (s32)f, 1, 1, t, 0x1000, 0);
        flag = 1;
        break;
    }
    case 0x341:
    case 0x343:
    case 0x34b:
        L.r.flags.raw |= 0x8000;
        switch (n->h18) {
        case 0x341:
            L.r.w0c = 0x3d;
            L.r.w10 = (u16)UnitType_FindAbilityEntryIndex(0x3d, 3);
            *(u32 *)(Unit_GetProperty(n->f10, 1) + 0x14) |= 0x2000;
            break;
        case 0x343:
            L.r.w0c = 0x1d5;
            L.r.w10 = (u16)UnitType_FindAbilityEntryIndex(0x1d5, 0x8f);
            break;
        case 0x34b:
            L.r.w0c = 0x154;
            L.r.w10 = (u16)UnitType_FindAbilityEntryIndex(0x154, 0x2b);
            break;
        }
        L.r.b0 = x;
        L.r.b1 = y;
        L.r.flags.raw |= 2;
        Battle_ResolveActionWithWeaponOverride(a, b, &L.r, n->f10, x, y, n->h18, e, (s32)f, 1, 1, 1, 0x1000, 0);
        flag = 1;
        break;
    case 0x336:
    case 0x337:
    case 0x338:
    case 0x348:
        L.r.flags.raw |= 0x100;
        L.r.w10 = n->h1c;
        switch (n->h18) {
        case 0x336:
            L.r.w0c = 0xda;
            break;
        case 0x337:
            L.r.w0c = 0xc7;
            break;
        case 0x338:
            L.r.w0c = 0x22d;
            break;
        case 0x348:
            L.r.w0c = 0x195;
            break;
        }
        L.r.b0 = x;
        L.r.b1 = y;
        L.r.flags.raw |= 2;
        L.r.flags.raw &= ~1;
        Battle_ResolveActionWithWeaponOverride(a, b, &L.r, n->f10, x, y, n->h18, e, (s32)f, 1, 1, 1, 0x1000, 0);
        flag = 1;
        break;
    case 0x344:
    case 0x346:
    case 0x34a:
    case 0x34c: {
        Tk *t;
        Ek *k;
        L.r.flags.raw |= 0x100;
        AbilityData_GetRecord(n->h1a);
        t = (Tk *)Battle_AppendActionResultNode(a);
        t->h30 = n->h18;
        t->h2c = 5;
        t->f38 = n->f10;
        k = Battle_AppendUnitResultNode(t, 0, 0);
        k->f10 = n->f10;
        k->nib = 1;
        k->h64 = 1;
        k->s6e = n->s1e;
        k->lo8++;
        ((u8 *)t)[0x34] = Unit_GetBattleSlotProperty(n->f10, 0x30);
        switch (n->h18) {
        case 0x344:
            if (e == 0) {
                Pl *p = (Pl *)n->f10;
                s32 v = p->h38 + n->s1e;
                if (v > p->h3a) v = p->h3a;
                p->h38 = v;
            }
            ((u8 *)k)[0x6d] = 2;
            ((u8 *)k)[0x6c] = 2;
            break;
        case 0x346:
            k->s6e = (s32)(((s64)(n->s1e * 4096) * 0x19a + 0x800) >> 12) >> 12;
            if (k->s6e <= 0) k->s6e = 1;
            if (e == 0) {
                Pl *p = (Pl *)n->f10;
                s32 v = p->h34 + k->s6e;
                if (v > p->h36) v = p->h36;
                p->h34 = v;
            }
            ((u8 *)k)[0x6d] = 2;
            ((u8 *)k)[0x6c] = 1;
            break;
        case 0x34c: {
            s32 v;
            k->s6e = (s32)(((s64)(n->s1e * 4096) * 0x333 + 0x800) >> 12) >> 12;
            v = k->s6e;
            if (v < -999) v = -999;
            else if (v > 999) v = 999;
            k->s6e = v;
            if (k->s6e <= 0) k->s6e = 1;
            if (e == 0) {
                Pl *p = (Pl *)n->f10;
                s32 w = p->h38 + k->s6e;
                if (w > p->h3a) w = p->h3a;
                p->h38 = w;
            }
            ((u8 *)k)[0x6d] = 2;
            ((u8 *)k)[0x6c] = 2;
            break;
        }
        case 0x34a: {
            s32 v;
            Z *z;
            t->h2c &= ~4;
            ((u8 *)k)[0x6d] = 2;
            ((u8 *)k)[0x6c] = 0;
            k->s6e = abs(n->s1e * 10);
            v = k->s6e;
            if (v < -999) v = -999;
            else if (v > 999) v = 999;
            k->s6e = v;
            z = Mem_AllocHeap5Tail(0x20);
            MI_CpuFill8(z, 0, 0x20);
            z->s10 = k->s6e;
            z->b1c = 1;
            *(u32 *)(a + 0x18) = List_Append(*(u32 *)(a + 0x18), z);
            SaveData_AdjustBoundedIntCounter((u16)z->s10);
            break;
        }
        }
        flag = 1;
        break;
    }
    }
    if (flag != 0) {
        if (BattleScript_CallUnitOutcomeHook(b + 0x94 + 0xc400, n->f10) != 0) {
            *(u32 *)(b + 0x930 + 0xc000) |= 8;
        }
    }
next:
    prev = n;
    n = n->next;
cond:
    if (n != 0) goto body;
}
