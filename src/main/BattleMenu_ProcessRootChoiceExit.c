#include "types.h"

typedef struct {
    u32 lo : 8;
    u32 state : 7;
    u32 x15 : 1;
    u32 nib : 4;
    u32 n20 : 8;
    u32 fA : 1;
    u32 fB : 1;
    u32 fC : 1;
    u32 fD : 1;
} W;

typedef struct {
    u8 p0[0x84];
    u32 f84;
    u8 p1[0x5b4 - 0x88];
    u32 f5b4;
    u32 f5b8;
    u8 p2[0x7e0 - 0x5bc];
    W w;
} S;

extern void Obj_ClearCurrentById(u32 a);
extern void MsgGroup_Unload(s32 a);
extern void Sound_PlayMenuEffect(s32 a);
extern void UiTextPanel_HideById(s32 a);
extern void HelpWindow_RequestClose(void);

s32 BattleMenu_ProcessRootChoiceExit(S *s)
{
    switch (s->w.state) {
    case 0:
        Obj_ClearCurrentById(s->f84);
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
        s->w.fA = 1;
        s->f5b8 = 0;
        s->f5b4 = 0x10000007;
        Sound_PlayMenuEffect(1);
        UiTextPanel_HideById(0x10);
        UiTextPanel_HideById(0x20);
        HelpWindow_RequestClose();
        return 1;
    default:
        return 0;
    }
}
