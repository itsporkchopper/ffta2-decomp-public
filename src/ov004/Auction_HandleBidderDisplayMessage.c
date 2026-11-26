#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
typedef struct { s8 active; u8 pad[3]; s32 x, velocity, delay; } N;
typedef struct { u32 heads[4]; s8 active; u8 pad11; s8 count; u8 pad13[5]; N nodes[16]; } E;
extern G (gAuction);
extern s8 (data_ov004_0213dd80[]);
extern s8 (data_021318a6[]);
extern u8 *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern u8 *UiElement_FindById(void *a, s32 b);
extern void UiObj_SetRect(void *self, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(void *self);
extern void UiObj_SaveRenderCounters(void *self);
extern void UiObj_RestoreRenderCounters(void *self);
extern s32 Stub_ReturnZero(void *self, s32 a);
extern void Auction_PlaySound(s32 a);
extern void Auction_DrawDecimalDigits(u8 *self, s16 x, s32 pal, u32 tile, s32 value, s32 flag);
extern void Auction_DrawSlotAtlasCell(u8 *self, s32 x, s32 y, u32 p, s32 n);
extern void func_ov004_021359d8(u8 *self, s32 a, s32 b, s32 c);
extern void func_ov004_02135a2c(u8 *self, s32 a, s32 b, s32 c);
extern void Auction_DrawProgressGauge(u8 *self);
extern void func_ov004_02138430(int a, int b, u8 *c, int d, int e, int f, int g);
extern void func_020a4600(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);

#define Q (gAuction.q)
#define W32(o) (*(s32 *)(Q + (o)))

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
s32 Auction_HandleBidderDisplayMessage(u8 *self, s32 *msg)
{
    s32 k;
    s32 base;
    s32 flag18;
    s32 v14;
    s32 v10;
    s32 r4;
    s32 y;
    s32 z; /* matching aid: always 0 where read (the ROM passes 1000); its
              def only adds one live value to the first schedule. Not
              set on every path in C; a second def breaks the match. */
    switch (*msg) {
    case 1: {
        u8 *r;
        u32 arg = *(u32 *)(Q + 0x24);
        u8 *t;
        if (self == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(self + 0x24, arg, 0, self);
        }
        t = UiElement_FindById(self + 0x24, 0x1e);
        *(s32 *)(Q + 0x9a4) = *(s16 *)(t + 0xc);
        UiObj_SetRect(self, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 0xa));
        if (self != 0) self[0x6b] = 1;
        UiObj_ShowTree(self);
        break;
    }
    case 0xb: {
        if (*(u32 *)(Q + 0x40) != 0 && *(u32 *)(Q + 0x44) != 0) {
            k = 0;
            goto kc;
        kb:
            {
                N *e2;
                E *ent = (E *)(Q + 0x114) + k;
                N *q;
                s32 i;
                s32 x;
                s32 j;
                flag18 = 0;
                if (ent->active == 0) goto kn;
                UiObj_SaveRenderCounters(self);
                j = 0;
                i = 0;
                base = (k * 0x1a + 0xe) << 12;
                x = 0x24000;
                goto ac;
            ab:
                *(s32 *)(Q + j * 8 + 0x7a4) = x;
                x += 0x6000;
                *(s8 *)(Q + j * 8 + 0x7a8) = 0;
                j++;
                i++;
            ac:
                if (i < ent->count) goto ab;
                if (k == 0) {
                    s32 f = 0;
                    i = 0;
                    goto fc;
                fb:
                    if (ent->nodes[i].active != 0) f = 1;
                    i++;
                fc:
                    if (i < 0x10) goto fb;
                    if (f == 0) {
                        s32 t = x;
                        s8 n;
                        n = data_ov004_0213dd80[W32(0x68)];
                        if (n != 0) {
                            i = 0;
                            goto bc;
                        bb:
                            i++;
                            *(s32 *)(Q + j * 8 + 0x7a4) = t;
                            t += 0x6000;
                            *(s8 *)(Q + j * 8 + 0x7a8) = 1;
                            j++;
                        bc:
                            if (i < n) goto bb;
                            flag18 = n;
                            v14 = t / 4096;
                            v10 = base / 4096;
                        }
                    }
                }
                if (W32(0x9a0) == 0) {
                    i = 0;
                    goto ic;
                ib:
                    {
                        e2 = ent->nodes;
                        q = e2 + i;
                        if (e2[i].active == 0) goto in;
                        if (q->delay != 0) {
                            q->delay = (s32)((u32)q->delay - 1);
                            goto in;
                        }
                        if (x < q->x) {
                            s32 t = (s32)((u32)q->velocity + 0x200);
                            q->velocity = t;
                            q->x = (s32)((u32)q->x - (u32)t);
                        }
                        if (x >= q->x) {
                            q->x = x;
                            q->active = 0;
                            ent->count = ent->count + 1;
                            if (W32(0x9f0) == 0) {
                                if (i == 0) Auction_PlaySound(0x8007);
                                else Auction_PlaySound(0x8008);
                            }
                        }
                        *(s32 *)(Q + j * 8 + 0x7a4) = q->x;
                        *(s8 *)(Q + j * 8 + 0x7a8) = 0;
                        j++;
                    }
                in:
                    i++;
                ic:
                    if (i < 0x10) goto ib;
                }
                y = base / 4096;
                Auction_DrawDecimalDigits(self, 0x1a, (s16)(y + 0xd), (s16)(k * 0xc8 + 0x64), ent->count, 0);
                z = 0;
                if (k == 0 && flag18 != 0 && W32(0x68) != 4) {
                    r4 = v14;
                    if (r4 >= 0xc0) {
                        r4 -= 0x36;
                        func_ov004_02135a2c(self, (s16)r4, (s16)v10, 0xfa0);
                    } else {
                        func_ov004_021359d8(self, (s16)r4, (s16)v10, 0xfa0);
                    }
                    Auction_DrawSlotAtlasCell(self, (s16)(r4 + 0x10), (s16)(v10 + 0x1d), 0xfa0, W32(0x68));
                    Auction_DrawDecimalDigits(self, (s16)(r4 + 0x2c), (s16)(v10 + 0x2c), 0x1388,
                                        **(u8 **)((u8 *)ent + W32(0x68) * 4), 0);
                }
                {
                    s32 c1 = 1;
                    i = 0;
                    goto mc;
                mb:
                    {
                        s32 pl;
                        u8 *e = Q + i * 8;
                        s32 fl;
                        u32 tex;
                        x = *(s32 *)(e + 0x7a4);
                        fl = *(s8 *)(e + 0x7a8);
                        if (fl == 0) {
                            tex = *(u32 *)(Q + 0x40);
                            pl = 0;
                        } else {
                            tex = *(u32 *)(Q + 0x44);
                            pl = c1;
                            c1++;
                        }
                        func_020a4600(tex, (s16)(x / 4096), (s16)y, 0, 0, (pl + 1) & 0xff, 0x1f, *(u32 *)(self + 0x44));
                    }
                    i++;
                mc:
                    if (i < j) goto mb;
                }
                UiObj_RestoreRenderCounters(self);
            }
        kn:
            k++;
        kc:
            if (k < 6) goto kb;
        }
        if (*(u32 *)(Q + 0x48) != 0) {
            k = 0;
            goto k2c;
        k2b:
            {
                u8 *g = Q;
                s32 v = *(s32 *)(g + k * 4 + 0xd0);
                if (v >= 0) {
                    s32 d = *(s32 *)(g + 0x9a4) - 8 + (s32)((u32)v * 0xd1) / *(s32 *)(g + 0x64);
                    func_020a4600(*(u32 *)(g + 0x48), (s16)d, 0xa9, (s16)(z + 1000), 0, 1, 0x1f, *(u32 *)(self + 0x44));
                }
            }
            k++;
        k2c:
            if (k < 8) goto k2b;
        }
        Auction_DrawProgressGauge(self);
        {
            u8 *e4 = *(u8 **)(Q + 0x954) + data_021318a6[0] * 0x1c;
            func_ov004_02138430(e4[0xa], e4[0x12], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xb], e4[0x13], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xc], e4[0x14], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xd], e4[0x15], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xe], e4[0x16], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xf], e4[0x17], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0x10], e4[0x18], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0x11], e4[0x19], self, 0xb2, 0xd1, 0xd, 0x1388);
        }
        break;
    }
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
