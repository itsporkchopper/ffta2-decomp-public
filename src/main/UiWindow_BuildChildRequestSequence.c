#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

typedef struct { u8 c; s32 v; } Cmd;
typedef struct { u8 b0; s32 f4; s32 f8; u16 h; u8 b146; u8 b147; void *f10; } E;
typedef struct { u8 pad[0x24]; u16 h24; void *o28; u8 pad2[8]; } A1;
typedef struct { u8 pad[0x4c]; u16 h4c; void *o50; } A2;
typedef struct {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad1[0x20];
    u8 b0a0;
    u8 pad2[0xb];
    u8 cnt;
    Cmd cmds[17];
    E e[3];
    A1 a1;
    A1 a3;
    A2 a2;
} O;
typedef struct { s32 id[3]; } Ids;
typedef struct { s32 f0; s32 f4; void *f8; } Cfg;

extern const Ids gUiWindowChildRequestConstructors;
extern void MI_CpuFill8(void *, s32, s32);
extern s32 UiObj_CallHandler(s32, Cfg *);
extern void UiSequence_SetCommands(O *, Cmd *, s32);
extern void UiObj_SetRect(O *, s32, s32, s32, s32);
extern void UiObj_ShowTree(O *);

void UiWindow_BuildChildRequestSequence(O *o, u8 *tbl)
{
    Ids ids = gUiWindowChildRequestConstructors;
    Cfg cfg;
    s32 fl[3];
    u16 h;
    s32 *f = fl;
    s32 i;
    Cmd *p;

    f[0] = 0;
    f[1] = 0;
    f[2] = 0;
    i = 0;
    o->b0a0 = 0;
    p = o->cmds;
    goto c1;
b1:
    f[tbl[i * 2 + 1]] = 1;
    p[0].c = 5;
    p[0].v = tbl[i * 2 + 2];
    o->cnt++;
    p[1].c = 0xb;
    p[1].v = (s32)&o->e[tbl[i * 2 + 1]];
    i++;
    p += 2;
    o->cnt++;
c1:
    if (i < tbl[0]) goto b1;

    p->c = 4;
    i = 0;
    p->v = 0;
    o->cnt++;
    p++;
    goto c2;
b2:
    p[0].c = 5;
    p[0].v = tbl[i * 2 + 8];
    o->cnt++;
    p[1].c = 0xc;
    p[1].v = tbl[i * 2 + 7];
    i++;
    p += 2;
    o->cnt++;
c2:
    if (i < tbl[0]) goto b2;

    i = 0;
    goto c3;
b3:
    p->c = 0xd;
    p->v = tbl[i * 2 + 7];
    i++;
    p++;
    o->cnt++;
c3:
    if (i < tbl[0]) goto b3;

    p->c = 0xa;
    i = 0;
    p->v = 0;
    o->cnt++;
    goto c4;
b4:
    o->e[i].b0 = i;
    o->e[i].f4 = ids.id[i];
    o->e[i].f8 = 0;
    o->e[i].h = 0;
    o->e[i].b146 = 0xff;
    o->e[i].b147 = i;
    i++;
c4:
    if (i < 3) goto b4;

    cfg.f0 = 0x12;
    if (fl[0] != 0) {
        MI_CpuFill8(&o->a1, 0, 0x34);
        cfg.f4 = 0;
        cfg.f8 = &o->a1;
        h = UiObj_CallHandler(o->f7c, &cfg);
        o->a1.o28 = o;
        o->a1.h24 = h;
        o->e[0].f10 = &o->a1;
    }
    if (fl[1] != 0) {
        MI_CpuFill8(&o->a2, 0, 0x54);
        cfg.f4 = 1;
        cfg.f8 = &o->a2;
        h = UiObj_CallHandler(o->f7c, &cfg);
        o->a2.o50 = o;
        o->a2.h4c = h;
        o->e[1].f10 = &o->a2;
    }
    if (fl[2] != 0) {
        MI_CpuFill8(&o->a3, 0, 0x34);
        cfg.f4 = 2;
        cfg.f8 = &o->a3;
        h = UiObj_CallHandler(o->f7c, &cfg);
        if (h == 0xffff) {
            o->e[2].f10 = 0;
        } else {
            o->e[2].f10 = &o->a3;
            o->a3.o28 = o;
            o->a3.h24 = h;
        }
    }
    UiSequence_SetCommands(o, o->cmds, o->cnt);
    UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(o);
}
