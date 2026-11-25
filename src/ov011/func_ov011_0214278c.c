#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 st;
} S;

extern void Task_Kill(S *);
extern void func_02089438(s32);
extern void PartyMenu_ProcessTask(S *);

void func_ov011_0214278c(S *s) {
    switch (s->st) {
    case 0:
        s->st = 3;
        break;
    case 2:
        s->st = 1;
        Task_Kill(s);
        func_02089438(0);
        break;
    default:
        PartyMenu_ProcessTask(s);
        break;
    }
}
