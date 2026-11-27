#include "types.h"
typedef struct { u8 pad[8]; u32 f8; } E;
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } P;
typedef struct { u16 h[7]; } Tab;
typedef struct { s32 k; u8 *p; u32 f8; } M;
extern const u8 gEventMessageSegmentTextElementIds[];
extern const u8 gEventMessageSegmentedTextPanelTransitionPreset[];
extern P *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 a, u32 b, u32 c, void *d);
extern E *UiElement_FindById(void *a, u32 b);
extern void UiText_SetString(E *e, u32 a, u32 b);
extern u32 Text_GetNextSegment(u32 a);
extern void UiObj_ConfigureTransitions(void *o, const u8 *p);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(void *o);
extern s32 Stub_ReturnZero(void *o, s32 a);
#pragma opt_lifetimes off
s32 EventMessage_HandleSegmentedTextPanelMessage(u8 *o, M *m)
{
    u32 buf[4];
    Tab tab;
    s32 i;
    u32 r7, r8;
    P *p;
    if (m->k == 1) {
        u32 x = *(u32 *)(m->p + 0x10);
        if (o == 0) p = 0;
        else p = UiElements_BuildFromLayout(o + 0x24, x, 0, o);
        tab = *(Tab *)gEventMessageSegmentTextElementIds;
        MI_CpuFill8(buf, 0, 0x10);
        {
            u32 a = EventScript_GetMessageData();
            EventMessage_ReadRecord(a, EventScript_GetSecondaryResourceSection(), m->f8, buf);
        }
        r7 = buf[1];
        r8 = buf[2];
        UiText_SetString(UiElement_FindById(o + 0x24, 0), r7, r8);
        i = 0;
        goto c1;
    b1:
        {
            E *e = UiElement_FindById(o + 0x24, tab.h[i]);
            e->f8 &= ~0x400000;
            UiText_SetString(e, 0, 0);
            i++;
        }
    c1:
        if (i < 7) goto b1;
        if (r7 != 0) {
            i = 0;
            goto c2;
        b2:
            {
                E *e;
                r7 = Text_GetNextSegment(r7);
                e = UiElement_FindById(o + 0x24, tab.h[i]);
                if (r7 == 0) goto done;
                e->f8 |= 0x400000;
                UiText_SetString(e, r7, r8);
                i++;
            }
        c2:
            if (i < 7) goto b2;
        }
    done:
        UiObj_ConfigureTransitions(o, gEventMessageSegmentedTextPanelTransitionPreset);
        UiObj_SetRect(o, p->h4, p->h6, p->h8, p->ha);
        UiObj_ShowTree(o);
    } else {
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
