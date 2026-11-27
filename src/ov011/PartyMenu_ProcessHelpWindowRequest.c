#include "types.h"

typedef struct {
    u8 pad0[0x5f2];
    u16 h5f2;
} Self;

typedef struct {
    u16 h0;
    u8 b2;
    s8 b3;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 pad4 : 6;
    u8 b5;
} Pkt;

extern s32 HelpWindow_IsClosed(void);
extern s32 HelpWindow_IsReady(void);
extern void HelpWindow_RequestClose(void);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 PartyMenu_GetEntryMode(void);
extern void HelpWindow_SetMessageWindowFlagNine(s32);
extern void HelpWindow_CreateFromRequest(Pkt *);
extern void HelpWindow_UpdateFromRequest(Pkt *);
extern void Sound_PlayMenuEffect(s32);
extern u16 PartyMenu_ResolveHelpContentKey(Self *, s32, u32);

static inline void build(Pkt *p, u16 v) {
    MI_CpuFill8(p, 0, 6);
    p->b3 = -16;
    if (v >= 0x9858 && v < 0x9858 + 1000) {
        p->h0 = v - 0x9858;
        p->f1 = 1;
    } else {
        p->h0 = v;
        p->f0 = 1;
    }
}

s32 PartyMenu_ProcessHelpWindowRequest(Self *self, s32 a, u32 b, s32 c, s32 d) {
    u16 v;
    Pkt pkt;
    if (HelpWindow_IsClosed()) {
        if (c != 0 || d != 0) {
            v = PartyMenu_ResolveHelpContentKey(self, a, b);
            if (v == 0xffff) {
                Sound_PlayMenuEffect(10);
            } else {
                build(&pkt, v);
                if (PartyMenu_GetEntryMode() == 3) {
                    HelpWindow_SetMessageWindowFlagNine(0);
                } else {
                    HelpWindow_SetMessageWindowFlagNine(1);
                }
                HelpWindow_CreateFromRequest(&pkt);
                self->h5f2 = v;
                return 3;
            }
        }
    } else if (HelpWindow_IsReady()) {
        if (c != 0 && d == 0) {
            HelpWindow_RequestClose();
            return 6;
        }
        v = PartyMenu_ResolveHelpContentKey(self, a, b);
        if (self->h5f2 != v && v != 0xffff) {
            build(&pkt, v);
            HelpWindow_UpdateFromRequest(&pkt);
            self->h5f2 = v;
        }
        return 3;
    }
    return 0;
}
