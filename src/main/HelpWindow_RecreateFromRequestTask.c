#include "types.h"
typedef struct { u8 pad[0xc]; void (*wait)(u32); } W;
extern u8 data_0211e0ec[];
extern u8 gHelpWindowObjectId[];
extern u8 gHelpWindowLastRequestStorage[];
extern void Obj_RequestCloseAndDestroyByIdPointer(void *);
extern s32 Obj_GetStateById(s32);
extern void HelpWindow_CreateFromRequest(void *);
void HelpWindow_RecreateFromRequestTask(W *w)
{
    Obj_RequestCloseAndDestroyByIdPointer(gHelpWindowObjectId);
    do {
        w->wait(1);
    } while (Obj_GetStateById(*(s32 *)(data_0211e0ec + 8)) != 6);
    HelpWindow_CreateFromRequest(gHelpWindowLastRequestStorage);
    do {
        w->wait(1);
    } while (Obj_GetStateById(*(s32 *)(data_0211e0ec + 8)) != 2);
    data_0211e0ec[1] = 1;
}
