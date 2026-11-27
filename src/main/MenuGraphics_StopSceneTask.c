#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    void (*f8)(void);
    s32 fc;
    s16 f10;
    s16 f12;
} E14;

extern s32 data_0213210c;
extern s32 data_02132110[];
extern E14 data_02132164[];
extern s32 data_02132108;
extern void Task_Kill(s32);
extern void MenuGraphics_ReleaseSubScreenBgAndObjResources(void);

void MenuGraphics_StopSceneTask(void)
{
    s32 i = data_02132110[data_0213210c];
    E14 *e = &data_02132164[i];
    if (data_02132108 != 0) {
        if (e->f8 != 0) {
            e->f8();
        }
        Task_Kill(data_02132108);
        data_02132108 = 0;
    }
    if (i == 3) {
        MenuGraphics_ReleaseSubScreenBgAndObjResources();
    }
}
