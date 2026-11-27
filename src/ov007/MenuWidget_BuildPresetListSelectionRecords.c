#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct { u8 type; u8 b1; u16 cnt; u16 f4; u16 f6; u16 *ptr; } E;
typedef struct { u8 n; u8 pad; u16 buf[0x201]; E e[3]; } G;

extern u32 MenuWidget_GetTextChoiceCount(u32 m);
extern u8 MenuWidget_GetListPresetCode(u32 m, u32 i);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 MenuWidget_CollectFilteredTextContentIdsThunk(u32 a, void *p, u32 r);
extern void MenuWidget_AssignEligibleTextContentOrderIfListGateClear(u32 c);
extern u32 MenuWidget_CollectFilteredEntryIdsThunk(u32 a, void *p, u32 r);
extern void MenuWidget_StartEntryCountdownThunk(u32 c);
extern u32 MenuWidget_CollectFilteredMessageImageIdsThunk(u32 a, void *p, u32 r);
extern void MenuWidget_AssignEligibleMessageImageOrder(u32 c);
extern u32 MenuWidget_GetMessageImageListBuiltFlag(void);
extern void MenuWidget_SetMessageImageListBuiltFlag(u32 a);
extern u8 data_ov007_02142970[];

void MenuWidget_BuildPresetListSelectionRecords(G *g, u32 mode)
{
    s32 i;
    u32 cnt;
    u32 off;
    u32 j;
    u16 *ptr;
    u32 rem;
    u8 t;
    u32 idx;
    E *e;
    u32 ofs;
    u8 *eb;
    if (mode >= 6) {
        return;
    }
    g->n = MenuWidget_GetTextChoiceCount(mode);
    MI_CpuFill8(g->e, 0, 0x24);
    off = 0;
    i = 0;
    goto cond;
body:
    ofs = i * 12;
    eb = (u8 *)g->e;
    e = (E *)(eb + ofs);
    e->type = MenuWidget_GetListPresetCode(mode, (u8)i);
    t = e->type;
    rem = 0x200 - off;
    switch (t) {
    case 0:
        if (data_ov007_02142970[0] == 0) {
            ptr = &g->buf[off];
            cnt = MenuWidget_CollectFilteredTextContentIdsThunk(3, ptr, rem);
            j = 0;
            goto c0;
b0:
            MenuWidget_AssignEligibleTextContentOrderIfListGateClear(((u8 *)ptr)[j]);
            j++;
c0:
            if (j < cnt) goto b0;
        } else {
            cnt = MenuWidget_CollectFilteredTextContentIdsThunk(4, &g->buf[off], rem);
        }
        break;
    case 1:
        cnt = MenuWidget_CollectFilteredEntryIdsThunk(0x1000010, &g->buf[off], rem);
        j = 0;
        goto c1;
b1:
        idx = off + j;
        MenuWidget_StartEntryCountdownThunk(g->buf[idx]);
        j++;
c1:
        if (j < cnt) goto b1;
        break;
    case 2:
        cnt = MenuWidget_CollectFilteredEntryIdsThunk(0x1000020, &g->buf[off], rem);
        j = 0;
        goto c2;
b2:
        idx = off + j;
        MenuWidget_StartEntryCountdownThunk(g->buf[idx]);
        j++;
c2:
        if (j < cnt) goto b2;
        break;
    case 3:
        cnt = MenuWidget_CollectFilteredEntryIdsThunk(0x1020000, &g->buf[off], rem);
        break;
    case 4:
        cnt = MenuWidget_CollectFilteredEntryIdsThunk(0x100, &g->buf[off], rem);
        break;
    case 5:
        cnt = MenuWidget_CollectFilteredEntryIdsThunk(0x2000, &g->buf[off], rem);
        break;
    case 6:
        cnt = MenuWidget_CollectFilteredEntryIdsThunk(0x40, &g->buf[off], rem);
        j = 0;
        goto c6;
b6:
        idx = off + j;
        MenuWidget_StartEntryCountdownThunk(g->buf[idx]);
        j++;
c6:
        if (j < cnt) goto b6;
        break;
    case 7:
        if (data_ov007_02142970[0] == 0) {
            ptr = &g->buf[off];
            cnt = MenuWidget_CollectFilteredMessageImageIdsThunk(3, ptr, rem);
            j = 0;
            goto c7;
b7:
            MenuWidget_AssignEligibleMessageImageOrder(((u8 *)ptr)[j]);
            j++;
c7:
            if (j < cnt) goto b7;
            if (MenuWidget_GetMessageImageListBuiltFlag() == 0) {
                MenuWidget_SetMessageImageListBuiltFlag(1);
            }
        } else {
            cnt = MenuWidget_CollectFilteredMessageImageIdsThunk(4, &g->buf[off], rem);
        }
        break;
    }
    g->e[i].cnt = cnt;
    g->e[i].f4 = 0;
    g->e[i].f6 = 0;
    g->e[i].ptr = &g->buf[off];
    off += cnt;
    if (off >= 0x200) {
        return;
    }
    i++;
cond:
    if (i < g->n) goto body;
}
