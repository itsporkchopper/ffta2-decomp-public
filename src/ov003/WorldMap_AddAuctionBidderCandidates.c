#include "types.h"
#pragma opt_lifetimes off

typedef struct G { u8 pad[0x88ac]; s32 w88ac; s32 w88b0; } G;
typedef struct A { u16 h0,h2; u8 b4,b5,b6,b7,b8,b9; u8 rest[38]; } A;
typedef struct B { u8 b0; u8 pad1[7]; u8 b8,b9,ba,bb,bc,bd,be,padf; } B;
extern u8 *gWorldMap;
extern s32 func_020e8b6c(void);
extern B *func_020cb7a8(u32 a);
extern u32 func_020e89b4(u32 a);
extern u32 func_020d3a5c(void);
extern A *func_020cb6c4(u32 a);
extern s32 SaveData_GetFlag(u16 a);
extern s32 func_020cad30(u32 a);
extern s32 SaveData_GetByteVariable(u16 a);
extern u8 *func_020cb738(u32 a);
extern u32 Rand_NextU32(u32 a);
extern void WorldMap_TryAddBidder(u32 a);

void WorldMap_AddAuctionBidderCandidates(u32 a)
{
    s32 t;
    s32 sc;
    B *r6;
    B *p;
    s32 found;
    s32 idx;
    s32 one;
    s32 pass;
    u32 lim;
    if (func_020e8b6c() >= 6) return;
    r6 = func_020cb7a8(func_020e89b4(a));
    lim = func_020d3a5c();
    pass = 0;
    goto pcond;
pbody:
    {
        idx = 0;
        one = 1;
        goto icond;
ibody:
        {
            p = (B *)func_020cb6c4(idx);
            t = 1;
            if (((A *)p)->h0 != 0 && ((A *)p)->h0 > lim) t = 0;
            if (((A *)p)->h2 != 0 && SaveData_GetFlag(((A *)p)->h2 + 0x2e0) == 0) t = 0;
            if (((A *)p)->b4 != 0 && func_020cad30(((A *)p)->b4) == 0) t = 0;
            if (((A *)p)->h0 == 0 && ((A *)p)->h2 == 0 && ((A *)p)->b4 == 0) t = 0;
            if (t == 0) goto inext;
            sc = 0;
            if (a == 2) sc = ((A *)p)->b5;
            if (a == 5) sc = ((A *)p)->b6;
            if (a == 9) sc = ((A *)p)->b7;
            if (a == 10) sc = ((A *)p)->b8;
            if (a == 0x11) sc = ((A *)p)->b9;
            t = found = 0;
            goto rel1cond;
rel1body:
            {
                p = func_020cb7a8(t);
                if (r6->b0 == p->bd) {
                    if (p->b8 != 0 && idx == SaveData_GetByteVariable(p->b8 + 0xa9)) found = one;
                    if (p->b9 != 0 && idx == SaveData_GetByteVariable(p->b9 + 0xa9)) found = 1;
                    if (p->ba != 0 && idx == SaveData_GetByteVariable(p->ba + 0xa9)) found = 1;
                    if (p->bb != 0 && idx == SaveData_GetByteVariable(p->bb + 0xa9)) found = 1;
                    if (p->bc != 0 && idx == SaveData_GetByteVariable(p->bc + 0xa9)) found = 1;
                }
            }
            t++;
rel1cond:
            if (t < 8) goto rel1body;
            t = 0;
            goto rel2cond;
rel2body:
            {
                p = func_020cb7a8(t);
                if (r6->b0 == p->be) {
                    if (p->b8 != 0 && idx == SaveData_GetByteVariable(p->b8 + 0xa9)) found = 1;
                    if (p->b9 != 0 && idx == SaveData_GetByteVariable(p->b9 + 0xa9)) found = 1;
                    if (p->ba != 0 && idx == SaveData_GetByteVariable(p->ba + 0xa9)) found = 1;
                    if (p->bb != 0 && idx == SaveData_GetByteVariable(p->bb + 0xa9)) found = 1;
                    if (p->bc != 0 && idx == SaveData_GetByteVariable(p->bc + 0xa9)) found = 1;
                }
            }
            t++;
rel2cond:
            if (t < 8) goto rel2body;
            if (found != 0) {
                sc += *func_020cb738(*(gWorldMap + idx + 0x888a));
            }
            if (pass == 5 && sc > 0) sc = 100;
            if (sc == 0) goto inext;
            if (Rand_NextU32(0) % 100 > (u32)sc) goto inext;
            WorldMap_TryAddBidder(idx);
            if (func_020e8b6c() == 6) return;
            if (((G *)gWorldMap)->w88b0 == func_020e8b6c()) return;
            if (func_020e8b6c() >= ((G *)gWorldMap)->w88ac) return;
inext:
            idx++;
        }
icond:
        if (idx < 0x20) goto ibody;
    }
    pass++;
pcond:
    if (pass < 6) goto pbody;
}
