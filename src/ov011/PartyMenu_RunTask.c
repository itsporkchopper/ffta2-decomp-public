#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 st;
} S;

extern void Task_Kill(S *);
extern void Scene_SetMenuTaskHandle(s32);
extern void PartyMenu_ProcessTask(S *);

void PartyMenu_RunTask(S *s) {
    switch (s->st) {
    case 0:
        s->st = 3;
        break;
    case 2:
        s->st = 1;
        Task_Kill(s);
        Scene_SetMenuTaskHandle(0);
        break;
    default:
        PartyMenu_ProcessTask(s);
        break;
    }
}
