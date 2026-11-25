#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct { s16 x, y; u16 z, w; } T8;
typedef struct { s16 x, y; } P;
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; u8 pad4[4]; } E8;
typedef struct { u8 pad0[3]; u8 b3; u8 pad4[0x18 - 4]; } E18;

typedef struct {
    u8 pad[4];
    s16 s4;
    s16 s6;
    u16 h8;
    u16 ha;
} Cfg;

typedef struct {
    u8 pad0[8];
    u32 lo : 22;
    u32 fl : 1;
    u32 hi : 9;
    s16 h0c;
    s16 h0e;
    u16 h10;
    u16 h12;
} B;

typedef struct {
    u8 pad[0x1c];
    s16 h1c;
    s16 h1e;
    u8 pad20[0x24 - 0x20];
    u8 sub[0x6b - 0x24];
    u8 b6b;
    s16 h6c;
    s16 h6e;
    u32 f70;
} S;

typedef struct {
    u8 pad0[0xd8];
    u8 *d8;
    u8 pad_dc[0xec - 0xdc];
    s32 ec;
    s32 f0;
    s32 f4;
    s32 f8;
    u8 bfc;
    u8 bfd;
    u8 bfe;
    u8 bff;
    s16 mi;
    s16 mi2;
    u8 pad_104[0x110 - 0x104];
    float f110;
    u8 pad114[0x13c - 0x114];
    E8 *f13c;
    E18 *f140;
    u8 pad144[0x18c - 0x144];
    s32 f18c;
    u8 pad190[0x83a0 - 0x190];
    T8 t83a0[0x15];
    u8 pad_8448[0x8448 - 0x83a0 - 0x15 * 8];
    s8 sb448[0x15];
    u8 pad_845d[0x8460 - 0x8448 - 0x15];
    s32 f460;
    s32 f464;
    s32 f468;
} G;

extern G *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];
extern const s8 gWorldMapAreaElementIds[];

extern Cfg *UiElements_BuildFromLayout(void *, s32, s32, void *);
extern void UiObj_SetRect(S *, s32, s32, u32, u32);
extern B *UiElement_FindById(void *, s32);
extern void *func_020afe8c(void *, s32);
extern s32 func_020afe10(void *);
extern void func_020b0b68(void *, u32);
extern void func_020b0bd0(void *, u32);
extern s32 func_ov003_0213380c(s32);
extern s32 func_020918b4(void);
extern u8 SaveData_GetByteVariable(u32);
extern s32 func_020cad30(s32);
extern void UiObj_SetXYScaleF32(S *, float);
extern s32 Stub_ReturnZero(S *, s32);

s32 WorldMap_HandleMapViewMessage(S *self, s32 *msg)
{
    s32 i;
    s32 j;
    s32 k;
    E8 *p2;
    B *o;
    s32 r8;
    s32 m;
    E8 *p;
    Cfg *q;
    s32 x;

    switch (*msg) {
    case 1:
        goto case1;
    case 8:
        goto case8;
    }
    goto deflt;
case1:
        x = gWorldMap->f18c;
        if (self == 0) {
            q = 0;
        } else {
            q = UiElements_BuildFromLayout(&self->sub, x, 0, self);
        }
        if (self != 0) self->f70 = 0x40000;
        if (self != 0) self->b6b = 1;
        UiObj_SetRect(self, q->s4, q->s6, q->h8, q->ha);
        gWorldMap->f4 = q->h8 - 0x100;
        gWorldMap->f8 = q->ha - 0xc0;
        i = 1;
        goto c1;
    b1:
        o = UiElement_FindById(&self->sub, gWorldMapAreaElementIds[i]);
        gWorldMap->t83a0[i].x = o->h0c;
        gWorldMap->t83a0[i].y = o->h0e;
        gWorldMap->t83a0[i].z = o->h10;
        gWorldMap->t83a0[i].w = o->h12;
        i++;
    c1:
        if ((u32)i < 0x15) goto b1;
    goto fin;
case8:
    if (gWorldMap->f460 == 0) {
        if (gWorldMap->f468 == 0) {
            gWorldMap->f464 -= 1;
            if (gWorldMap->f464 < 10) {
                gWorldMap->f464 = 11;
                gWorldMap->f468 = 1;
            }
        } else {
            gWorldMap->f464 += 1;
            if (gWorldMap->f464 > 0x1f) {
                gWorldMap->f464 = 0x1e;
                gWorldMap->f468 = 0;
            }
        }
    }
    gWorldMap->f460 += 1;
    gWorldMap->f460 = gWorldMap->f460 % 2;
    {
        s32 sel = gWorldMapAreaPointIndices[gWorldMap->mi2];
        P *t = (P *)(gWorldMap->d8 + 8);
        s32 ty = t[sel].y;
        s32 tx = t[sel].x;
        if (self != 0) {
            self->h6c = tx;
            self->h6e = ty;
        }
    }
    {
        void *list = UiElement_FindById(&self->sub, 0);
        i = 0;
        goto c2;
    b2:
        func_020b0b68(func_020afe8c(list, i), gWorldMap->bff);
        i++;
    c2:
        if (i < func_020afe10(list)) goto b2;
    }
    i = 0;
    goto c3;
b3:
    gWorldMap->sb448[i] = 0;
    i++;
c3:
    if (i < 0x15) goto b3;
    k = 0;
    goto c4;
b4:
    p = gWorldMap->f13c + k;
    i = p->b1;
    goto c5;
b5:
    if (func_ov003_0213380c(i) == 0) goto n5;
    m = gWorldMap->f140[i].b3;
    if (m == 0) goto n5;
    p2 = gWorldMap->f13c + m;
    r8 = p2->b1;
    goto c6;
b6:
    j = gWorldMap->f140[r8].b3;
    if (j != 0 && k == j && func_ov003_0213380c(r8) == 0) {
        *(s8 *)((u8 *)gWorldMap + m + 0x8448) = 1;
    }
    r8++;
c6:
    if (r8 <= p2->b2) goto b6;
n5:
    i++;
c5:
    if (i <= p->b2) goto b5;
    k++;
c4:
    if (k <= 0x14) goto b4;
    r8 = gWorldMap->mi;
    if (func_020918b4() != 0 || SaveData_GetByteVariable(0x14) == 1) r8 = -1;
    i = 1;
    goto c7;
b7:
    o = UiElement_FindById(&self->sub, gWorldMapAreaElementIds[i]);
    func_020b0b68(o, (i == r8) ? gWorldMap->bfc : gWorldMap->bfd);
    j = func_020cad30(i);
    o->fl = j;
    if (j != 0) {
        if (gWorldMap->sb448[i] != 0 && r8 >= 0) {
            func_020b0bd0(o, gWorldMap->f464 & 0xff);
        } else {
            func_020b0bd0(o, 0x1f);
        }
    }
    i++;
c7:
    if ((u32)i < 0x15) goto b7;
    UiObj_SetXYScaleF32(self, gWorldMap->f110);
    self->h1c = (-gWorldMap->ec) / 4096;
    self->h1e = (-gWorldMap->f0) / 4096;
    goto fin;
deflt:
    return Stub_ReturnZero(self, 0);
fin:
    return 0;
}
