#include "types.h"
typedef struct { u8 pad[0xc]; void (*wait)(u32); } W;
extern u8 gHelpWindowMessageFlagNineSourceStorage[];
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
    } while (Obj_GetStateById(*(s32 *)(gHelpWindowMessageFlagNineSourceStorage + 8)) != 6);
    HelpWindow_CreateFromRequest(gHelpWindowLastRequestStorage);
    do {
        w->wait(1);
    } while (Obj_GetStateById(*(s32 *)(gHelpWindowMessageFlagNineSourceStorage + 8)) != 2);
    gHelpWindowMessageFlagNineSourceStorage[1] = 1;
}
