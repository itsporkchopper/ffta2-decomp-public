#include "types.h"
typedef struct { u8 b0; u8 b1; u16 h2; u16 h4; u16 h6; void *f8; } R;
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; u16 h4; u8 pad6[6]; u8 pad[0x400]; } T;
typedef struct {
    u8 pad0[0x84];
    s32 f84_0 : 1;
    s32 f84_1 : 1;
    s32 f84_2 : 1;
    s32 f84_3 : 1;
    u8 pad88[0x4c];
    void *fd4;
} O;
extern struct { u32 pad; u8 *p; } gMenuWidgetTimedEntryFlowState;
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern s32 MenuWidget_GetListPresetVisibleRowCount(s32);
extern void MenuWidget_MapTouchHitToPadInput(void *, u16 *, u16 *, s32);
s32 MenuWidget_StepHostListSelection(O *o)
{
    u16 a;
    u16 b;
    s32 cnt;
    R *r;
    u32 idx;
    u32 t;
    u32 v;
    a = Pad_GetPressed();
    b = Pad_GetRepeat();
    if (!o->f84_3) return -1;
    r = &((R *)(gMenuWidgetTimedEntryFlowState.p + 0x410))[gMenuWidgetTimedEntryFlowState.p[0xd]];
    cnt = MenuWidget_GetListPresetVisibleRowCount(gMenuWidgetTimedEntryFlowState.p[1]);
    MenuWidget_MapTouchHitToPadInput(o->fd4, &a, &b, 0x100);
    if (b & 0x200) {
        if (r->h6 == 0) {
            if (a & 0x200) {
                r->h6 = r->h2 - 1;
                r->h4 = r->h2 - cnt;
            } else {
                return -1;
            }
        } else {
            r->h6 = r->h6 - 1;
            if (r->h6 < r->h4) r->h4 = r->h6;
        }
    } else if (b & 0x100) {
        if (r->h6 == r->h2 - 1) {
            if (a & 0x100) {
                r->h6 = 0;
                r->h4 = 0;
            } else {
                return -1;
            }
        } else {
            r->h6 = r->h6 + 1;
            if (r->h6 >= r->h4 + cnt) r->h4 = r->h6 - (cnt - 1);
        }
    } else {
        return -1;
    }
    idx = r->h6;
    t = gMenuWidgetTimedEntryFlowState.p[1];
    switch (t) {
    case 0:
    case 4:
    case 5:
        v = ((u8 *)r->f8)[idx];
        break;
    default:
        v = ((u16 *)r->f8)[idx];
        break;
    }
    r->b1 = idx - r->h4;
    return (s16)v;
}
