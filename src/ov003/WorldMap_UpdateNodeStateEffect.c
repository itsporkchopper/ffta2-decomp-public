#include "types.h"

struct Obj;
typedef struct {
    u8 pad0[2];
    s16 s2;
    u8 pad4[8];
    s32 c;
    s32 d10;
    s32 f14;
    u8 pad18[4];
    s8 f1c;
    s8 f1d;
    s8 f1e;
    s8 f1f;
    struct Obj *o;
    u8 pad24[4];
    s32 f28;
    s32 f2c;
} E;

typedef struct Obj {
    u8 pad0[2];
    s16 s2;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 h;
    s32 f14[12];
    s32 f44;
    s32 f48;
    s32 f4c;
} Obj;

typedef struct {
    u8 pad0[0x204];
    Obj *p[16];
    s8 st[16];
    u8 pad1[0x8360 - 0x254];
    E *e;
} G;

extern G *gWorldMap;
extern s32 SaveData_GetByteVariable(u16 a);
extern s32 SaveData_GetFlag(u16 a);
extern void SaveData_SetFlag(u16 a, s32 b);
extern void SaveData_SetByteVariable(u16 a, s32 b);
extern s32 EfxCommon_CreateInstanceHandleThunk(u8 a, void *b, void *c);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32 a, s32 b);
extern void Efx_RequestHandleRelease(s32 a);
extern void WorldMap_PlaySound(s32 a);
extern void WorldMap_ReleaseNodeStateEffect(s32 i);
extern Obj *WorldMap_AllocateEffectSlot(void);

#define EN(i) (gWorldMap->e + (i))
#define FLG8391 (*(s8 *)((u8 *)gWorldMap + 0x8391))

void WorldMap_UpdateNodeStateEffect(s32 a, s32 i, s32 c, s32 *f1, s32 *f2)
{
    s32 r;
    E *e = EN(i);
    r = SaveData_GetByteVariable(a + 0xe4);

    switch (r) {
    case 9:
        return;
    case 0xa:
    case 0xb:
        if (c == 0) return;
        if (SaveData_GetFlag(a + 0x58d) == 0) return;
        if (FLG8391 == 0) return;
        if (e->f1d != 0) {
            if (e->f1f != 0) {
                e->f1d = e->f1d - 1;
            }
            return;
        }
        {
            Obj *o = e->o;
            s32 h = o->h;
            s32 v;
            switch (e->f1e) {
            case 0:
                EfxCommon_StartCachedInstanceSequenceFromByteId(h, 2);
                e->f1e = 1;
                e->f1d = 0x3c;
                if (*f1 == 0) {
                    WorldMap_PlaySound(0x8004);
                    *f1 = 1;
                }
                return;
            case 1:
                Efx_RequestHandleRelease(h);
                e->f14 = 9;
                v = EfxCommon_CreateInstanceHandleThunk(9, &e->o->f14[0], &e->o->f4c);
                e->o->h = v;
                EfxCommon_StartCachedInstanceSequenceFromByteId(v, 3);
                e->f1e = 2;
                e->f1d = 0x3c;
                if (*f1 == 0) {
                    WorldMap_PlaySound(0x8003);
                    *f1 = 1;
                }
                return;
            case 2:
                SaveData_SetFlag(a + 0x58d, 0);
                e->f1e = 0;
                SaveData_SetByteVariable(a + 0xe4, 9);
                return;
            }
        }
        return;
    case 0x19:
        if (c == 0) return;
        gWorldMap->st[i] = r;
        SaveData_SetFlag(a + 0x58d, 0);
        return;
    default:
        break;
    }

    if (r != gWorldMap->st[i]) {
        if (r == 0) {
            if (e->f1e == 0) {
                e->s2 = 1;
                e->f1d = 0x3c;
                e->f1e = 1;
                EfxCommon_StartCachedInstanceSequenceFromByteId(gWorldMap->p[i]->h, 2);
                if (*f1 == 0) {
                    WorldMap_PlaySound(0x8004);
                    *f1 = 1;
                }
                return;
            }
            if (e->f1d != 0) {
                if (e->f1f != 0) {
                    e->f1d = e->f1d - 1;
                }
                return;
            }
            e->f1e = 0;
            e->s2 = 0;
            WorldMap_ReleaseNodeStateEffect(i);
            return;
        }

        if (c == 0) return;
        WorldMap_ReleaseNodeStateEffect(i);
        {
            Obj *o = WorldMap_AllocateEffectSlot();
            gWorldMap->p[i] = o;
            o->f44 = 0x1000;
            o->s2 = 1;
            o->f4 = e->c << 12;
            o->f8 = e->d10 << 12;
            o->fc = 0;
            switch (r) {
            case 2:
            case 3:
            case 0xc:
            case 0xd:
                o->f48 = e->f28;
                break;
            default:
                o->f48 = e->f2c;
                break;
            }
            o->f4c = 0x1f;
            o->h = EfxCommon_CreateInstanceHandleThunk(r, &o->f14[0], &o->f4c);
            {
                s32 s;
                if (SaveData_GetFlag(a + 0x58d) != 0) {
                    s = 0x1e;
                } else {
                    EfxCommon_StartCachedInstanceSequenceFromByteId(o->h, 1);
                    s = 0;
                }
                e->f1d = s;
            }
            e->f1e = 0;
            gWorldMap->st[i] = r;
        }
        return;
    }
    if (r == 0 || c == 0) return;
    if (SaveData_GetFlag(a + 0x58d) == 0) return;
    if (FLG8391 == 0) return;
    if (e->f1d != 0) {
        if (e->f1f != 0) {
            e->f1d = e->f1d - 1;
        }
        return;
    }
    switch (e->f1e) {
    case 0:
        EfxCommon_StartCachedInstanceSequenceFromByteId(gWorldMap->p[i]->h, 3);
        e->f1e = 1;
        e->f1d = 0x3c;
        if (*f2 == 0) {
            WorldMap_PlaySound(0x8003);
            *f2 = 1;
        }
        break;
    case 1:
        SaveData_SetFlag(a + 0x58d, 0);
        e->f1e = 0;
        break;
    }
}
