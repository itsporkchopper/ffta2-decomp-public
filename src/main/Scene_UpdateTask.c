#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 pad;
    u16 h4;
} P;
typedef struct {
    u32 a, b, c;
} T;
typedef struct {
    u8 pad[8];
    u32 state;
} O;

extern u32 data_02126168;
extern u8 gSceneDefaultRecordStorage[];
extern P *gSceneCurrentRecordPointerStorage;
extern u16 gCurrentSceneId;
extern T gSceneTable[];
extern u16 gRequestedSceneId;

extern void MI_CpuFill8(u8 *p, u32 v, u32 n);
extern void SoftReset_ClearInhibit(u32 n);
extern void Task_Create(u32 a, u32 b, u32 c, u32 d);
extern void Task_KillById(u32 a);

void Scene_UpdateTask(O *self)
{
    T *t;
    u32 z;
    switch (self->state) {
    case 0:
        z = 0;
        data_02126168 = z + 1;
        gSceneCurrentRecordPointerStorage = (P *)gSceneDefaultRecordStorage;
        MI_CpuFill8(gSceneDefaultRecordStorage, z, 8);
        gSceneCurrentRecordPointerStorage->h4 = 1;
        self->state = 1;
        return;
    case 1:
        if (gSceneCurrentRecordPointerStorage->h4 == 1) {
            z = 0;
        data_02126168 = z + 1;
            gSceneCurrentRecordPointerStorage = (P *)gSceneDefaultRecordStorage;
            MI_CpuFill8(gSceneDefaultRecordStorage, z, 8);
            gSceneCurrentRecordPointerStorage->h4 = 1;
        }
        gCurrentSceneId = gSceneCurrentRecordPointerStorage->h4;
        if (gSceneCurrentRecordPointerStorage->h4 == 9) {
            SoftReset_ClearInhibit(0);
        }
        t = &gSceneTable[gCurrentSceneId];
        Task_Create(0, t->a, t->b, 0x80);
        gRequestedSceneId = 0xffff;
        self->state = 3;
        return;
    case 3:
        if (gRequestedSceneId == 0xffff) {
            return;
        }
        if (!(gRequestedSceneId & 0x8000)) {
            return;
        }
        *(vu32 *)0x04000540 = 1;
        Task_KillById(0x80);
        gRequestedSceneId = gRequestedSceneId & 0x7fff;
        gSceneCurrentRecordPointerStorage->h4 = gRequestedSceneId;
        self->state = 1;
        return;
    }
}
