#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 pad11;
    u16 f12;
} S;

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 pad7[9];
    u8 b10;
    u8 b11;
    u16 h12;
    u8 pad14[0x38 - 0x14];
    u32 w38;
} T;

typedef struct {
    u16 h0, h2, h4, h6;
} R;

typedef struct {
    u32 pad0;
    u8 b4;
} G;

extern s32 (data_021299c4[]);
extern s32 (data_021299bc[]);
extern const u8 (data_0211c380[]);
extern const u8 (data_0211c338[]);
extern const u8 (data_0211c354[]);
extern struct { u32 pad0; u8 b4; } data_02129998;
extern T *UiTexture_FindByName(const void *p);
extern R *UiTexture_GetRect(T *t, s32 i);
extern s32 UiTexture_GetPaletteAddress(T *t, s32 z);

#define REG(a) (*(vu32 *)(a))
static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ REG(0x40004a8) = (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_TexPlttBase(u32 addr, u32 fmt) { REG(0x40004ac) = addr >> (4 - (fmt == 2)); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ REG(0x40004a4) = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Color(u32 c) { REG(0x4000480) = c; }
static inline void G3_MtxMode(u32 m) { REG(0x4000440) = m; }
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 n) { REG(0x4000448) = n; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Begin(u32 p) { REG(0x4000500) = p; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
#define G3_TexCoord(s, t) (REG(0x4000488) = (u32)(u16)(s16)((s32)(s) >> 8) | ((u32)(u16)(s16)((s32)(t) >> 8) << 16))
#define G3_Vtx(x, y, z) (REG(0x400048c) = (u32)(u16)(s16)(x) | ((u32)(u16)(s16)(y) << 16), REG(0x400048c) = (u32)(u16)(s16)(z))

#pragma opt_propagation off
void UiInlineGraphic_DrawQuad(S *s0)
{
    u32 fmt;
    S *s = s0;
    u8 pw;
    u32 a11;
    s32 idx;
    s32 py;
    u32 a9;
    u32 tex;
    T *t;
    s32 id;
    u32 sz;
    R *r;
    u8 ph;
    u32 sza;
    u32 szb;
    s32 px;

    switch (s->f0) {
    case 10:
    case 11:
        idx = *(volatile s32 *)&s->f0 - 10u;
        tex = data_021299c4[idx];
        sz = data_021299bc[idx];
        a11 = 1;
        py = 0;
        ph = 0x10;
        a9 = 1;
        px = 0;
        pw = 0x10;
        fmt = 3;
        break;
    default:
        t = UiTexture_FindByName(data_0211c380);
        id = s->f0;
        if (id >= 0x19 && id <= 0x1b) {
            data_02129998.b4++;
            if (data_02129998.b4 == 0xf0) {
                data_02129998.b4 = 0;
            }
            r = UiTexture_GetRect(t, data_0211c338[(u8)((u32)s->f0 + ((s32)((u32)data_02129998.b4 >> 3) % 3))]);
        } else {
            r = UiTexture_GetRect(t, data_0211c338[id]);
        }
        szb = t->h12;
        sza = data_0211c354[s->f0];
        fmt = t->b6;
        a11 = t->b10;
        a9 = t->b11;
        tex = t->w38;
        sz = sza * szb + UiTexture_GetPaletteAddress(t, 0);
        px = r ? r->h0 : 0;
        py = r ? r->h2 : 0;
        pw = (r ? r->h4 : 0) & 0xff;
        ph = (r ? r->h6 : 0) & 0xff;
        break;
    }
    G3_TexImageParam(fmt, 1, a11, a9, 0, 0, 1, tex);
    G3_TexPlttBase(sz, fmt);
    G3_PolygonAttr(0, 0, 3, 0x1f, s->f10, 0);
    G3_PushMtx();
    G3_Translate(s->f4, s->f8, s->fc);
    G3_Color(s->f12);
    G3_Begin(1);
    G3_TexCoord(px << 12, py << 12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord(px << 12, (py + ph) << 12);
    G3_Vtx(0, ph, 0);
    G3_TexCoord((px + pw) << 12, (py + ph) << 12);
    G3_Vtx(pw, ph, 0);
    G3_TexCoord((px + pw) << 12, py << 12);
    G3_Vtx(pw, 0, 0);
    G3_End();
    G3_PopMtx(1);
}
